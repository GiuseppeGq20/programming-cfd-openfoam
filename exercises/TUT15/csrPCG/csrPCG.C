#include "csrPCG.H"
#include "PrecisionAdaptor.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{
    defineTypeNameAndDebug(csrPCG, 0);

    lduMatrix::solver::addsymMatrixConstructorToTable<csrPCG>
        addcsrPCGSymMatrixConstructorToTable_;
}


// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

Foam::csrPCG::csrPCG
(
    const word& fieldName,
    const lduMatrix& matrix,
    const FieldField<Field, scalar>& interfaceBouCoeffs,
    const FieldField<Field, scalar>& interfaceIntCoeffs,
    const lduInterfaceFieldPtrsList& interfaces,
    const dictionary& solverControls
)
:
    lduMatrix::solver
    (
        fieldName,
        matrix,
        interfaceBouCoeffs,
        interfaceIntCoeffs,
        interfaces,
        solverControls
    )
{
}


// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

Foam::solverPerformance Foam::csrPCG::scalarSolve
(
    solveScalarField& psi,
    const solveScalarField& source,
    const direction cmpt
) const
{
    // TODO
    // Implement the PCG (preconditioned conjugate gradient method) 
    // algorithm as described here: 
    // https://en.wikipedia.org/wiki/Conjugate_gradient_method
    // and use the CSR format to perform the SpMVM kernel.

    // --- Setup class containing solver performance data
    solverPerformance solverPerf
    (
        lduMatrix::preconditioner::getName(controlDict_) + typeName,
        fieldName_
    );

    const label nCells = psi.size();

    // --- Auxiliary fields
    // TODO

    // --- Auxiliary variables
    // TODO

    // --- Calculate A * psi_0 (using the CSR format)
    // TODO

    // --- Calculate initial residual field
    // r_0 = b - A * psi_0

    // uncomment
    /* matrix().setResidualField
    (
        ConstPrecisionAdaptor<scalar, solveScalar>(r)(),
        fieldName_,
        false
    );*/ 

    // --- Calculate normalisation factor
    // TODO

    // --- Calculate normalised residual norm
    // TODO

    // --- Select and construct the preconditioner
    if (!preconPtr_)
    {
        preconPtr_ = lduMatrix::preconditioner::New
        (
            *this,
            controlDict_
        );
    }

    // --- Precondition residual
    // M z_0 = r_0
    // TODO

    // p_0 = z_0
    // TODO

    // --- Solver iteration
    do
    {
        // --- Compute r_k^T * z_k
        // TODO

        // --- Compute A * p_k (using the CSR format)
        // TODO 

	// --- Compute p_k^T * A * p_k
        // TODO

        // --- Test for singularity (uncomment)
        // if (solverPerf.checkSingularity(mag(pAp)/normFactor)) break;

        // --- Compute alpha 
        // alpha_k = r_k^T * z_k / p_k^T * A * p_k
        // TODO

        // --- Update solution and residual
        // psi_k+1 = psi_k + alpha_k * p_k
	// TODO

        // r_k+1 = r_k - alpha_k * A * p_k
        // TODO

        // Update finalResidual
        // TODO

        // --- if r_k+1 < tol (abs or rel) then exit loop
        // TODO

        // --- Precondition residual
        // M z_k+1 = r_k+1
        // TODO

        // --- Compute r_k^T * z_k
        // TODO

     	// --- Compute beta = r_k+1^T * z_k+1 / (r_k * z_k)
        // TODO

        // --- Update search directions
        // p_k+1 = z_k+1 + beta_k * p_k
        // TODO
    } while
    (
        (
          ++solverPerf.nIterations() < maxIter_
        )
     || solverPerf.nIterations() < minIter_
    );

    // uncomment
    /* matrix().setResidualField
    (
        ConstPrecisionAdaptor<scalar, solveScalar>(r)(),
        fieldName_,
        false
    ); */

    return solverPerf;
}

Foam::solverPerformance Foam::csrPCG::solve
(
    scalarField& psi_s,
    const scalarField& source,
    const direction cmpt
) const
{
    PrecisionAdaptor<solveScalar, scalar> tpsi(psi_s);
    return scalarSolve
    (
        tpsi.ref(),
        ConstPrecisionAdaptor<solveScalar, scalar>(source)(),
        cmpt
    );
}

// ************************************************************************* //

