#include "fvCFD.H"
#include "csrMatrix.H"

using namespace Foam;

int main(int argc, char *argv[])
{
    argList::addNote
    (
        "Convert the FV Laplace matrix from orderedLDU format to CSR format;\n"
	"Compare the sumMag of the result of the SpMVM kernel using a random vector\n"
	"and the matrix in both formats."
    );

    #include "setRootCase.H"
    #include "createTime.H"
    #include "createMesh.H"

    Info<< "Reading field p\n" << endl;
    volScalarField p
    (
        IOobject
        (
            "p",
            runTime.timeName(),
            mesh,
            IOobject::MUST_READ,
            IOobject::AUTO_WRITE
        ),
        mesh
    );

    // Laplace equation
    fvScalarMatrix pEqn
    (
        fvm::laplacian(p)
    );

    // Laplace equation in CSR format
    csrMatrix pCSREqn(pEqn);
    
    // Aux fields (x, y)
    const label nCells = mesh.nCells();
    scalarField x(nCells, 0.);
    scalarField y(nCells, 0.);

    // Initialize field x with random number between 0. and 1.
    Random::uniformGeneratorOp<scalar> gen(0., 1.);
    for(int celli=0; celli<nCells; ++celli)
    {
        x[celli] = gen(); 
    }

    // Perform y = A * x with the native data structure
    pEqn.Amul(y, x, pEqn.boundaryCoeffs().component(0), p.boundaryField().scalarInterfaces(), 0);
    Info << "LDU Amul: " << gSumMag(y) << nl;

    // Perform y = A * x with the CSR data structure
    y = 0.;
    pCSREqn.Amul(y, x, pEqn.boundaryCoeffs().component(0), p.boundaryField().scalarInterfaces(), 0);
    Info << "CSR Amul: " << gSumMag(y) << nl;

    return 0;
}
