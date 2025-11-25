#include "IOstreams.H"
#include "Random.H"
#include "Field.H"
#include "primitiveFields.H"

#include "argList.H"
#include "parRun.H"

using namespace Foam;

int main(int argc, char *argv[])
{

    // this create args than prepare all the prerequisite amd those various checks for running a foam solver
    //#include "setRootCase.H" 

    // simpler version to just initialize mpi
    ParRunControl control;
    control.runPar(argc,argv);

    Pout << "Hello foam " << "\n";

    // sync
    UPstream::barrier(UPstream::commWorld());

    const label N = 100;
    //find the max globally across multiple local fields


    // sum the component of all the elements of all local fields
    


    // evaluate the global scalar product between all the local fields


    return 0;
}