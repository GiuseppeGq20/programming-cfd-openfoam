#include "fvCFD.H"
#include "matrixNorms.H"

using namespace Foam;

int main(int argc, char *argv[])
{
    Foam::argList::addNote
    (
        "Test FOAM code"
    );

    #include "setRootCaseLists.H"
    #include "createTime.H"
    #include "createMesh.H"

    #include "genericEq.H" //Initializes a fvScalarMatrix pEqn

    Info << "testMatrix Frobenius norm is = " << frobeniusNorm(testMatrix) << nl;

    return 0;
}
