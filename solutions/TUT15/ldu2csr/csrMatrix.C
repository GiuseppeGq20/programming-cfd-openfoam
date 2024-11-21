#include "fvMesh.H"

// * * * * * * * * * * * * Constructors * * * * * * * * * * * * * * * * * * * //

Foam::csrMatrix::csrMatrix
(
    const lduMatrix& matrix
)
: mesh(matrix.mesh())
{
    const label nCells = matrix.diag().size();
    const label nIntFaces = matrix.upper().size();

    valuePtr_  = std::make_unique<scalarField>(nCells + 2*nIntFaces);
    colIndPtr_ = std::make_unique<scalarField>(nCells + 2*nIntFaces);
    rowIndPtr_ = std::make_unique<scalarField>(nCells + 1, 0);

    convert(matrix.diag(), matrix.upper(), matrix.lower());
}


// * * * * * * * * * * * * * * * Member functions  * * * * * * * * * * * * * //

void Foam::csrMatrix::convert
(
    const scalarField& diag, 
    const scalarField& upper, 
    const scalarField& lower
) 
{
    const label nCells = diag.size();
    const labelList& owner = mesh.lduAddr().lowerAddr();
    const labelList& neigh = mesh.lduAddr().upperAddr();
    const labelList& losort = mesh.lduAddr().losortAddr();
    const labelList& ownerStart = mesh.lduAddr().ownerStartAddr();
    const labelList& losortStart = mesh.lduAddr().losortStartAddr();

    scalarField& value = *valuePtr_;
    scalarField& colInd = *colIndPtr_;
    scalarField& rowInd = *rowIndPtr_;

    // conversion
    label counter = 0;
    for (label celli=0; celli<nCells; ++celli)
    {
        // lower contribution (blue values)
        for (label facei=losortStart[celli]; facei<losortStart[celli+1]; ++facei)
        {
            value[counter] = lower[losort[facei]];
            colInd[counter] = owner[losort[facei]];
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
            colInd[counter] = neigh[facei];
            counter++;
        }

        rowInd[celli+1] = counter;
    }
}

void Foam::csrMatrix::Amul(scalarField& y, const scalarField& x) const
{
    const label nCells = x.size();
	
    scalarField& value = *valuePtr_;
    scalarField& colInd = *colIndPtr_;
    scalarField& rowInd = *rowIndPtr_;

    y = 0.;

    // CSR loop    
    for (label celli=0; celli<nCells; ++celli)
    {
        for (label facei=rowInd[celli]; facei<rowInd[celli+1]; ++facei)
        {
            y[celli] += value[facei]*x[colInd[facei]];
        }
    }
}
