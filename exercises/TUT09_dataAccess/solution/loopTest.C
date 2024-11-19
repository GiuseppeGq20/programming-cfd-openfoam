#include "fvCFD.H"

using namespace Foam;

int main(int argc, char *argv[])
{
    argList::addNote
    (
        "Test FOAM code"
    );

    #include "setRootCase.H"
    #include "createTime.H"
    #include "createMesh.H"

    const label nCells = mesh.nCells();
    const label nIntFaces = mesh.nInternalFaces();
    const labelList& owner = mesh.owner();
    const labelList& neigh = mesh.neighbour();
    const labelList& losort = mesh.lduAddr().losortAddr();
    const labelList& ownerStart = mesh.lduAddr().ownerStartAddr();
    const labelList& losortStart = mesh.lduAddr().losortStartAddr();

    scalarField surfField(nIntFaces, Zero);
    forAll(surfField, facei)
    {
        surfField[facei] = facei/2;
    }

    scalarField fld_1(nCells, Zero);
    scalarField fld_2(nCells, Zero);

    for(label facei=0; facei<nIntFaces; ++facei)
    {
        fld_1[owner[facei]] += surfField[facei];
        fld_1[neigh[facei]] += surfField[facei];
    }

    Info << "sum(fld_1) = " << sum(fld_1) << nl;

    forAll(fld_2, celli)
    {
        for(label facei=ownerStart[celli]; facei<ownerStart[celli+1]; ++facei)
        {
            fld_2[owner[facei]] += surfField[facei];
        }
        for(label facei=losortStart[celli]; facei<losortStart[celli+1]; ++facei)
        {
            fld_2[celli] += surfField[losort[facei]];
        }
    }

    Info << "sum(fld_2) = " << sum(fld_2) << nl;

    Info << "fld_1 == fld_2: " << (fld_1 == fld_2) << nl;

    /*---- ADVANCED ----*/

    const cellList& cells = mesh.cells();
    scalarField fld_3(nCells, Zero);

    forAll(fld_3, celli)
    {
        forAll(cells[celli], cellFacei)
        {
            const label facei = cells[celli][cellFacei];
            if(facei < nIntFaces)
            {
                fld_3[celli] += surfField[facei];
            }
        }
    }

    Info << "sum(fld_3) = " << sum(fld_3) << nl;

    Info << "fld_1 == fld_3: " << (fld_1 == fld_3) << nl;

    return 0;
}
