/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2011-2016 OpenFOAM Foundation
    Copyright (C) 2018-2021 OpenCFD Ltd.
-------------------------------------------------------------------------------
License
    This file is part of OpenFOAM.

    OpenFOAM is free software: you can redistribute it and/or modify it
    under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    OpenFOAM is distributed in the hope that it will be useful, but WITHOUT
    ANY WARRANTY; without even the implied warranty of MERCHANTABILITY or
    FITNESS FOR A PARTICULAR PURPOSE.  See the GNU General Public License
    for more details.

    You should have received a copy of the GNU General Public License
    along with OpenFOAM.  If not, see <http://www.gnu.org/licenses/>.

\*---------------------------------------------------------------------------*/

#include "cellLoopGaussGrad.H"
#include "extrapolatedCalculatedFvPatchField.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

template<class Type>
Foam::tmp
<
    Foam::GeometricField
    <
        typename Foam::outerProduct<Foam::vector, Type>::type,
        Foam::fvPatchField,
        Foam::volMesh
    >
>
Foam::fv::cellLoopGaussGrad<Type>::gradf
(
    const GeometricField<Type, fvsPatchField, surfaceMesh>& ssf,
    const word& name
)
{
    typedef typename outerProduct<vector, Type>::type GradType;
    typedef GeometricField<GradType, fvPatchField, volMesh> GradFieldType;

    const fvMesh& mesh = ssf.mesh();

    tmp<GradFieldType> tgGrad
    (
        new GradFieldType
        (
            IOobject
            (
                name,
                ssf.instance(),
                mesh,
                IOobject::NO_READ,
                IOobject::NO_WRITE
            ),
            mesh,
            dimensioned<GradType>(ssf.dimensions()/dimLength, Zero),
            fvPatchFieldBase::extrapolatedCalculatedType()
        )
    );

    GradFieldType& gGrad = tgGrad.ref();

    // const labelUList& neighbour = mesh.neighbour();
    const vectorField& Sf = mesh.Sf();

    /* ADD LIST REFERENCES THAT MAY BE NEEDED */

    const labelList& losort = mesh.lduAddr().losortAddr();
    const labelList& ownerStart = mesh.lduAddr().ownerStartAddr();
    const labelList& losortStart = mesh.lduAddr().losortStartAddr();

    Field<GradType>& igGrad = gGrad;
    const Field<Type>& issf = ssf;

    /* IMPLEMENT YOUR CELL LOOP GRADIENT HERE */

    forAll(igGrad, celli)
    {
        // Loop over all faces celli is the owner of
        for(label facei=ownerStart[celli]; facei<ownerStart[celli + 1]; ++facei)
        {
            const GradType Sfssf = Sf[facei]*issf[facei];
            igGrad[celli] += Sfssf;
        }

        // Loop over all faces celli is the neighbour of
        for(label loIdx=losortStart[celli]; loIdx<losortStart[celli + 1]; ++loIdx)
        {
            const label facei = losort[loIdx];
            const GradType Sfssf = Sf[facei]*issf[facei];
            igGrad[celli] -= Sfssf;
        }
    }

    // or with cellList
    // const labelUList& owner = mesh.owner();
    // const cellList& clist = mesh.cells();
    // const label nInternal = mesh.nInternalFaces();
    // forAll(clist, celli)
    // {
    //     const labelList& cell = clist[celli];
    //     forAll(cell,i)
    //     {
    //         const label facei = cell[i];
    //         // add contribution of only internal faces
    //         if (facei < nInternal)
    //         {
    //             // keep the sign consistent
    //             GradType Sfssf = Sf[facei]*issf[facei];
    //             Sfssf = (owner[facei] == celli) ? Sfssf : -Sfssf;

    //             igGrad[celli] += Sfssf;
    //         }
    //     }
    // }

    // Add gradient contribution from boundary faces
    forAll(mesh.boundary(), patchi)
    {
        const labelUList& pFaceCells =
            mesh.boundary()[patchi].faceCells();

        const vectorField& pSf = mesh.Sf().boundaryField()[patchi];

        const fvsPatchField<Type>& pssf = ssf.boundaryField()[patchi];

        forAll(mesh.boundary()[patchi], facei)
        {
            igGrad[pFaceCells[facei]] += pSf[facei]*pssf[facei];
        }
    }

    igGrad /= mesh.V();

    gGrad.correctBoundaryConditions();

    return tgGrad;
}


template<class Type>
Foam::tmp
<
    Foam::GeometricField
    <
        typename Foam::outerProduct<Foam::vector, Type>::type,
        Foam::fvPatchField,
        Foam::volMesh
    >
>
Foam::fv::cellLoopGaussGrad<Type>::calcGrad
(
    const GeometricField<Type, fvPatchField, volMesh>& vsf,
    const word& name
) const
{
    typedef typename outerProduct<vector, Type>::type GradType;
    typedef GeometricField<GradType, fvPatchField, volMesh> GradFieldType;

    tmp<GradFieldType> tgGrad
    (
        gradf(tinterpScheme_().interpolate(vsf), name)
    );
    GradFieldType& gGrad = tgGrad.ref();

    correctBoundaryConditions(vsf, gGrad);

    return tgGrad;
}


template<class Type>
void Foam::fv::cellLoopGaussGrad<Type>::correctBoundaryConditions
(
    const GeometricField<Type, fvPatchField, volMesh>& vsf,
    GeometricField
    <
        typename outerProduct<vector, Type>::type, fvPatchField, volMesh
    >& gGrad
)
{
    auto& gGradbf = gGrad.boundaryFieldRef();

    forAll(vsf.boundaryField(), patchi)
    {
        if (!vsf.boundaryField()[patchi].coupled())
        {
            const vectorField n
            (
                vsf.mesh().Sf().boundaryField()[patchi]
              / vsf.mesh().magSf().boundaryField()[patchi]
            );

            gGradbf[patchi] += n *
            (
                vsf.boundaryField()[patchi].snGrad()
              - (n & gGradbf[patchi])
            );
        }
     }
}


// ************************************************************************* //

