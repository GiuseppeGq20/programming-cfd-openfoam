#include "fvCFD.H"

int main(int argc, char *argv[])
{
    #include "addCheckCaseOptions.H"
    #include "setRootCaseLists.H"
    #include "createTime.H"
    #include "createMesh.H"
    #include "createFields.H"

    while (runTime.loop())
    {
        Info<< "Time = " << runTime.timeName() << nl << endl;

        U.correctBoundaryConditions();
        p.correctBoundaryConditions();
        T.correctBoundaryConditions();

        runTime.write();
    }

    Info<< "End" << endl;
    return 0;
}
