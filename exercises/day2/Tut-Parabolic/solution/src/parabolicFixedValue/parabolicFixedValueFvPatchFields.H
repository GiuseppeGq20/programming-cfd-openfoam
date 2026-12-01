/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
Description
    Declare the scalar and vector aliases for the tutorial patch field.

\*---------------------------------------------------------------------------*/

#ifndef TutParabolic_parabolicFixedValueFvPatchFields_H
#define TutParabolic_parabolicFixedValueFvPatchFields_H

#include "parabolicFixedValueFvPatchField.H"
#include "fvPatchFieldMacros.H"

namespace Foam
{
    makePatchTypeFieldTypedef(scalar, parabolicFixedValue);
    makePatchTypeFieldTypedef(vector, parabolicFixedValue);
}

#endif


// ************************************************************************* //
