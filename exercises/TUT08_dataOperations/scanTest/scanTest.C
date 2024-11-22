#include "argList.H"
#include "scanFunctions.H"
#include "Random.H"

using namespace Foam;

int main(int argc, char *argv[])
{
    argList::addNote
    (
        "Test FOAM code"
    );

    List<scalar> lstOrig(10, Zero);

    // Initialize x field with random number between 0. and 1.
    Random::uniformGeneratorOp<scalar> gen(-1., 1.);

    forAll(lstOrig, i)
    {
        lstOrig[i] = gen();
    }

    Info << "Original list = " << lstOrig << nl;

    Info << "Sum of original list = " << sum(lstOrig) << nl;
    
    Info << nl << "Scanned(+) list = " << exclusiveSum<scalar>(lstOrig).ref() << nl;

    //If ADVANCED // Info << nl << "Scanned(-) list = " << exclusiveSub<scalar>(lstOrig).ref() << nl;

    return 0;
}
