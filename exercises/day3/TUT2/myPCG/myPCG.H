#ifndef Foam_myPCG_H
#define Foam_myPCG_H

#include "lduMatrix.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

/*---------------------------------------------------------------------------*\
                             Class myPCG Declaration
\*---------------------------------------------------------------------------*/

class myPCG
:
    public lduMatrix::solver
{
    // Private Member Functions
        //- Cached preconditioner
        mutable autoPtr<lduMatrix::preconditioner> preconPtr_;

        //- No copy construct
        myPCG(const myPCG&) = delete;

        //- No copy assignment
        void operator=(const myPCG&) = delete;

public:

    //- Runtime type information
    TypeName("myPCG");

    // Constructors

        //- Construct from matrix components and solver controls
        myPCG
        (
            const word& fieldName,
            const lduMatrix& matrix,
            const FieldField<Field, scalar>& interfaceBouCoeffs,
            const FieldField<Field, scalar>& interfaceIntCoeffs,
            const lduInterfaceFieldPtrsList& interfaces,
            const dictionary& solverControls
        );


    //- Destructor
    virtual ~myPCG() = default;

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

