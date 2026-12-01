/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
Description
    Update and register the scalar and vector parabolic patch fields.

\*---------------------------------------------------------------------------*/

#include "parabolicFixedValueFvPatchFields.H"
#include "volFields.H"
#include "addToRunTimeSelectionTable.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

template<>
void parabolicFixedValueFvPatchField<scalar>::updateCoeffs()
{
    if (this->updated())
    {
        return;
    }

    // TODO 2: Assign the scalar profile with operator==.
    fixedValueFvPatchField<scalar>::updateCoeffs();
}

template<>
void parabolicFixedValueFvPatchField<vector>::updateCoeffs()
{
    if (this->updated())
    {
        return;
    }

    // TODO 3: Put the profile in the x component and force-assign it.
    fixedValueFvPatchField<vector>::updateCoeffs();
}

makePatchFieldType(scalar, parabolicFixedValue);
makePatchFieldType(vector, parabolicFixedValue);

} // End namespace Foam


// ************************************************************************* //
