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

    const scalarField fld(profile());
    this->operator==(fld);
    fixedValueFvPatchField<scalar>::updateCoeffs();
}

template<>
void parabolicFixedValueFvPatchField<vector>::updateCoeffs()
{
    if (this->updated())
    {
        return;
    }

    const scalarField values(profile());
    Field<vector> fld(this->size());
    forAll(fld, facei)
    {
        fld[facei] = vector(values[facei], 0, 0);
    }
    this->operator==(fld);
    fixedValueFvPatchField<vector>::updateCoeffs();
}

makePatchFieldType(scalar, parabolicFixedValue);
makePatchFieldType(vector, parabolicFixedValue);

} // End namespace Foam


// ************************************************************************* //
