#include "csrMatrix.H"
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
    // --- Setup class containing solver performance data
    solverPerformance solverPerf
    (
        lduMatrix::preconditioner::getName(controlDict_) + typeName,
        fieldName_
    );

    const label nCells = psi.size();

    // --- Auxiliary fields
    solveScalarField Apsi(nCells);
    solveScalarField Ap(nCells);
    solveScalarField p(nCells);
    solveScalarField z(nCells);

    // --- Auxiliary variables
    solveScalar zr;
    solveScalar zrold;
    solveScalar pAp;

    // convert the LDU matrix into a CSR matrix
    csrMatrix csrMat(matrix_);

    // --- Calculate A * psi_0
    // matrix_.Amul(Apsi, psi, interfaceBouCoeffs_, interfaces_, cmpt);
    csrMat.Amul(Apsi, psi, interfaceBouCoeffs_, interfaces_, cmpt);

    // --- Calculate initial residual field
    // r_0 = b - A * psi_0
    solveScalarField r(source - Apsi);

    matrix().setResidualField
    (
        ConstPrecisionAdaptor<scalar, solveScalar>(r)(),
        fieldName_,
        false
    );

    // --- Calculate normalisation factor
    solveScalar normFactor = this->normFactor(psi, source, Apsi, p);

    // --- Calculate normalised residual norm
    solverPerf.initialResidual() =
        gSumMag(r, matrix().mesh().comm())
       /normFactor;
    solverPerf.finalResidual() = solverPerf.initialResidual();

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
    preconPtr_->precondition(z, r, cmpt);

    // p_0 = z_0
    p = z;

    // --- Solver iteration
    do
    {
        // --- Compute r_k^T * z_k
        zr = gSumProd(z, r, matrix().mesh().comm());

        // --- Compute A * p_k
        // matrix_.Amul(Ap, p, interfaceBouCoeffs_, interfaces_, cmpt);
     	csrMat.Amul(Ap, p, interfaceBouCoeffs_, interfaces_, cmpt);

	// --- Compute p_k^T * A * p_k
        pAp = gSumProd(p, Ap, matrix().mesh().comm());

        // --- Test for singularity
        if (solverPerf.checkSingularity(mag(pAp)/normFactor)) break;

        // --- Compute alpha 
        // alpha_k = r_k^T * z_k / p_k^T * A * p_k
        solveScalar alpha = zr / pAp;

        // --- Update solution and residual
        // psi_k+1 = psi_k + alpha_k * p_k
        psi += alpha * p;
	    
        // r_k+1 = r_k - alpha_k * A * p_k
        r -= alpha * Ap;
            
        solverPerf.finalResidual() = gSumMag(r, matrix().mesh().comm()) / normFactor;
   
        // --- if r_k+1 < tol (abs or rel) then exit loop
        if (solverPerf.checkConvergence(tolerance_, relTol_)) break;

        zrold = zr;

        // --- Precondition residual
        // M z_k+1 = r_k+1
        preconPtr_->precondition(z, r, cmpt);

        // --- Compute r_k^T * z_k
        zr = gSumProd(z, r, matrix().mesh().comm());

     	// --- Compute beta = r_k+1^T * z_k+1 / (r_k * z_k)
        solveScalar beta = zr/zrold;

        // --- Update search directions
        // p_k+1 = z_k+1 + beta_k * p_k
        p = z + beta * p;
    } while
    (
        (
          ++solverPerf.nIterations() < maxIter_
        )
     || solverPerf.nIterations() < minIter_
    );

    matrix().setResidualField
    (
        ConstPrecisionAdaptor<scalar, solveScalar>(r)(),
        fieldName_,
        false
    );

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

