#include "argList.H"
#include "scanFunctions.H"


int main(int argc, char *argv[])
{
    Foam::argList::addNote
    (
        "Test FOAM code"
    );

    Foam::List<Foam::scalar> lstOrig(9, Foam::Zero);
    forAll(lstOrig, i)
    {
        lstOrig[i] = i*1.5+(-1.0)*1;
    }

    Foam::Info << "Original list = " << lstOrig << Foam::nl;

    Foam::Info << "Sum of original list = " << Foam::sum(lstOrig) << Foam::nl;
    
    Foam::Info << Foam::nl << "Scanned(+) list = " << Foam::exclusiveSum<Foam::scalar>(lstOrig).ref() << Foam::nl;

    //If ADVANCED // Foam::Info << Foam::nl << "Scanned(-) list = " << Foam::exclusiveDiff<Foam::scalar>(lstOrig).ref() << Foam::nl;

    return 0;
}
