#include "fvMesh.H"

// * * * * * * * * * * * * Constructors * * * * * * * * * * * * * * * * * * * //

Foam::csrMatrix::csrMatrix
(
    const lduMatrix& matrix
)
: matrix_(matrix)
{
    // allocation (TODO)
    // valuePtr_  = std::make_unique<scalarField>();
    // colIndPtr_ = std::make_unique<scalarField>();
    // rowIndPtr_ = std::make_unique<scalarField>();

    convert();
}


// * * * * * * * * * * * * * * * Member functions  * * * * * * * * * * * * * //

void Foam::csrMatrix::convert
(
) 
{
    // Get references to sparsity pattern and matrix coefficients
    // TODO

    scalarField& value = *valuePtr_;
    scalarField& colInd = *colIndPtr_;
    scalarField& rowInd = *rowIndPtr_;

    // LDU2CSR conversion loop
    // TODO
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

    // CSR loop    
    // TODO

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
