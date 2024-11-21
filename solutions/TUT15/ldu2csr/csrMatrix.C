#include "fvMesh.H"

// * * * * * * * * * * * * Constructors * * * * * * * * * * * * * * * * * * * //

Foam::csrMatrix::csrMatrix
(
    const lduMatrix& matrix
)
: matrix_(matrix)
{
    const label nCells = matrix.diag().size();
    const label nIntFaces = matrix.upper().size();

    valuePtr_  = std::make_unique<scalarField>(nCells + 2*nIntFaces);
    colIndPtr_ = std::make_unique<scalarField>(nCells + 2*nIntFaces);
    rowIndPtr_ = std::make_unique<scalarField>(nCells + 1, 0);

    convert();
}


// * * * * * * * * * * * * * * * Member functions  * * * * * * * * * * * * * //

void Foam::csrMatrix::convert
(
) 
{
    const labelList& lAddr = matrix_.lduAddr().lowerAddr(); // owner
    const labelList& uAddr = matrix_.lduAddr().upperAddr(); // neigh
    const labelList& losort = matrix_.lduAddr().losortAddr();
    const labelList& ownerStart = matrix_.lduAddr().ownerStartAddr();
    const labelList& losortStart = matrix_.lduAddr().losortStartAddr();

    const scalarField& diag = matrix_.diag();
    const scalarField& upper = matrix_.upper();
    const scalarField& lower = matrix_.lower();

    scalarField& value = *valuePtr_;
    scalarField& colInd = *colIndPtr_;
    scalarField& rowInd = *rowIndPtr_;

    label counter = 0;
    const label nCells = diag.size();
    for (label celli=0; celli<nCells; ++celli)
    {
        // lower contribution (blue values)
        for (label facei=losortStart[celli]; facei<losortStart[celli+1]; ++facei)
        {
            value[counter] = lower[losort[facei]];
            colInd[counter] = lAddr[losort[facei]];
            counter++;
        }

        // diagonal contribution (red value)
        value[counter] = diag[celli];
        colInd[counter] = celli;
        counter++;

        // upper contribution (green values)
        for (label facei=ownerStart[celli]; facei<ownerStart[celli+1]; ++facei)
        {
            value[counter] = upper[facei];
            colInd[counter] = uAddr[facei];
            counter++;
        }

        rowInd[celli+1] = counter;
    }
}

void Foam::csrMatrix::Amul
(
    scalarField& Apsi, 
    const scalarField& psi,
    const FieldField<Field, scalar>& interfaceBouCoeffs,
    const lduInterfaceFieldPtrsList& interfaces,
    const direction cmpt
) const
{
    const label nCells = psi.size();
	
    scalarField& value = *valuePtr_;
    scalarField& colInd = *colIndPtr_;
    scalarField& rowInd = *rowIndPtr_;

    const label startRequest = UPstream::nRequests();

    // Initialise the update of interfaced interfaces
    matrix_.initMatrixInterfaces
    (
        true,
        interfaceBouCoeffs,
        interfaces,
        psi,
        Apsi,
        cmpt
    );

    Apsi = 0.;

    // CSR loop    
    for (label celli=0; celli<nCells; ++celli)
    {
        for (label facei=rowInd[celli]; facei<rowInd[celli+1]; ++facei)
        {
            Apsi[celli] += value[facei]*psi[colInd[facei]];
        }
    }

    // Update interface interfaces
    matrix_.updateMatrixInterfaces
    (
        true,
        interfaceBouCoeffs,
        interfaces,
        psi,
        Apsi,
        cmpt,
        startRequest
    );
}
