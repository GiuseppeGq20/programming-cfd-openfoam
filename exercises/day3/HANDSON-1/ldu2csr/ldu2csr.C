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

    // Init case
    // TODO

    Info<< "Reading field p\n" << endl;
    // TODO

    // Laplace equation in LDU format
    // TODO

    // Laplace equation in CSR format
    // TODO

    // Aux fields (x, y)
    // TODO check the memory allocation size
    const label nCells = 0.;
    scalarField x(nCells, 0.);
    scalarField y(nCells, 0.);

    // Initialize field x with random number between 0. and 1.
    Random::uniformGeneratorOp<scalar> gen(0., 1.);
    for(int celli=0; celli<nCells; ++celli)
    {
        x[celli] = gen(); 
    }

    // Perform y = A * x with the native data structure
    // TODO

    Info << "LDU Amul: " << gSumMag(y) << nl;

    // Perform y = A * x with the CSR data structure
    // TODO

    Info << "CSR Amul: " << gSumMag(y) << nl;

    return 0;
}
