#include "fvCFD.H"

using namespace Foam;

bool checkEquality(Field<scalar> fld1, Field<scalar> fld2)
{
    bool test = (fld1 == fld2);
    scalar tol = 1e-15;
    if(!test)
    {
        scalar avgDiffMag = sumMag(fld1 - fld2)/fld1.size();
        if(avgDiffMag < tol)
        {
            test = true;
        }
    }
    return test;
}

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

    // Initialize x field with random number between 0. and 1.
    Random::uniformGeneratorOp<scalar> gen(0., 1.);

    scalarField surfField(nIntFaces, Zero);
    forAll(surfField, facei)
    {
        surfField[facei] = gen();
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
            fld_2[celli] += surfField[facei];
        }
        for(label loIdx=losortStart[celli]; loIdx<losortStart[celli+1]; ++loIdx)
        {
            fld_2[celli] += surfField[losort[loIdx]];
        }
    }

    Info << "sum(fld_2) = " << sum(fld_2) << nl;

    Info << "fld_1 == fld_2: " << checkEquality(fld_1, fld_2) << nl;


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

    Info << "fld_1 == fld_3: " << checkEquality(fld_1, fld_3) << nl;

    return 0;
}
