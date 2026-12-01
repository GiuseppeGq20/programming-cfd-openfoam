/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
Description
    Construct, map and write the patch field and evaluate its scalar profile.

\*---------------------------------------------------------------------------*/

#include "parabolicFixedValueFvPatchField.H"
#include "fvPatchFieldMapper.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

template<class Type>
parabolicFixedValueFvPatchField<Type>::parabolicFixedValueFvPatchField
(
    const fvPatch& p,
    const Internal& iF
)
:
    fixedValueFvPatchField<Type>(p, iF),
    Umax_(1),
    axis_(1)
{}

template<class Type>
parabolicFixedValueFvPatchField<Type>::parabolicFixedValueFvPatchField
(
    const fvPatch& p,
    const Internal& iF,
    const dictionary& dict
)
:
    fixedValueFvPatchField<Type>(p, iF, dict),
    Umax_(dict.get<scalar>("Umax")),
    axis_(dict.get<label>("axis"))
{}

template<class Type>
parabolicFixedValueFvPatchField<Type>::parabolicFixedValueFvPatchField
(
    const parabolicFixedValueFvPatchField& ptf,
    const fvPatch& p,
    const Internal& iF,
    const fvPatchFieldMapper& mapper
)
:
    fixedValueFvPatchField<Type>(ptf, p, iF, mapper),
    Umax_(ptf.Umax_),
    axis_(ptf.axis_)
{}

template<class Type>
parabolicFixedValueFvPatchField<Type>::parabolicFixedValueFvPatchField
(
    const parabolicFixedValueFvPatchField& ptf,
    const Internal& iF
)
:
    fixedValueFvPatchField<Type>(ptf, iF),
    Umax_(ptf.Umax_),
    axis_(ptf.axis_)
{}

template<class Type>
scalarField parabolicFixedValueFvPatchField<Type>::profile() const
{
    // TODO 1: Extract Cf.component(axis_). Use global extrema to normalize
    // the face coordinates. Return Umax_*(1 - r*r) on each inlet face.
    return scalarField(this->size(), Umax_);
}

template<class Type>
void parabolicFixedValueFvPatchField<Type>::write(Ostream& os) const
{
    fixedValueFvPatchField<Type>::write(os);
    os.writeEntry("Umax", Umax_);
    os.writeEntry("axis", axis_);
}

} // End namespace Foam


// ************************************************************************* //
