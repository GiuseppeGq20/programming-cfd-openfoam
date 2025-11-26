#ifndef Foam_csrPCG_H
#define Foam_csrPCG_H

#include "lduMatrix.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

/*---------------------------------------------------------------------------*\
                             Class csrPCG Declaration
\*---------------------------------------------------------------------------*/

class csrPCG
:
    public lduMatrix::solver
{
    // Private Member Functions
        //- Cached preconditioner
        mutable autoPtr<lduMatrix::preconditioner> preconPtr_;

        //- No copy construct
        csrPCG(const csrPCG&) = delete;

        //- No copy assignment
        void operator=(const csrPCG&) = delete;

public:

    //- Runtime type information
    TypeName("csrPCG");

    // Constructors

        //- Construct from matrix components and solver controls
        csrPCG
        (
            const word& fieldName,
            const lduMatrix& matrix,
            const FieldField<Field, scalar>& interfaceBouCoeffs,
            const FieldField<Field, scalar>& interfaceIntCoeffs,
            const lduInterfaceFieldPtrsList& interfaces,
            const dictionary& solverControls
        );


    //- Destructor
    virtual ~csrPCG() = default;

    // Member Functions

        //- Solve the matrix with this solver
        virtual solverPerformance scalarSolve
        (
            solveScalarField& psi,
            const solveScalarField& source,
            const direction cmpt=0
        ) const;

        //- Solve the matrix with this solver
        virtual solverPerformance solve
        (
            scalarField& psi,
            const scalarField& source,
            const direction cmpt=0
        ) const;
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //

