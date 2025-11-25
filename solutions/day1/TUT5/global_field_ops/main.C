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

    const scalarField f1(N,UPstream::myProcNo()+1);
    const auto resultMax(gMax(f1));
    Info<<"resultMax: "<<resultMax <<endl;
    
    // note that each process holds the result
    Pout<<"resultMax on proc: " << resultMax << endl;
    // sync
    UPstream::barrier(UPstream::commWorld());

    // sum the component of all the elements of all local fields
    
    vector v = (UPstream::myProcNo()+1)*vector::one;
    vectorField f2(N,v);

    // all to all reduction
    const vector resultSum = gSumCmptMag(f2);
    Info<<"resultSum: "<<resultSum<<endl;

    // evaluate the global scalar product between all the local fields

    vectorField f3(N,vector::one);
    vectorField f4(N,vector::one);

    const scalar result = gSumProd(f3,f4);
    Info<<"scalar product result: "<<result<<endl;

    return 0;
}