/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
Class
    Foam::parabolicFixedValueFvPatchField

Description
    Fixed-value patch field for the parabolic inlet exercise.

\*---------------------------------------------------------------------------*/

#ifndef TutParabolic_parabolicFixedValueFvPatchField_H
#define TutParabolic_parabolicFixedValueFvPatchField_H

#include "fixedValueFvPatchField.H"

namespace Foam
{

template<class Type>
class parabolicFixedValueFvPatchField
:
    public fixedValueFvPatchField<Type>
{
    using Internal = DimensionedField<Type, volMesh>;

    scalar Umax_;
    label axis_;

    scalarField profile() const;

public:

    TypeName("parabolicFixedValue");

    parabolicFixedValueFvPatchField
    (
        const fvPatch& p,
        const Internal& iF
    );

    parabolicFixedValueFvPatchField
    (
        const fvPatch& p,
        const Internal& iF,
        const dictionary& dict
    );

    parabolicFixedValueFvPatchField
    (
        const parabolicFixedValueFvPatchField& ptf,
        const fvPatch& p,
        const Internal& iF,
        const fvPatchFieldMapper& mapper
    );

    parabolicFixedValueFvPatchField
    (
        const parabolicFixedValueFvPatchField& ptf,
        const Internal& iF
    );

    parabolicFixedValueFvPatchField
    (
        const parabolicFixedValueFvPatchField&
    ) = delete;

    tmp<fvPatchField<Type>> clone(const Internal& iF) const override
    {
        return fvPatchField<Type>::Clone(*this, iF);
    }

    void updateCoeffs() override;
    void write(Ostream& os) const override;
};

template<>
void parabolicFixedValueFvPatchField<scalar>::updateCoeffs();

template<>
void parabolicFixedValueFvPatchField<vector>::updateCoeffs();

} // End namespace Foam

#ifdef NoRepository
    #include "parabolicFixedValueFvPatchField.C"
#endif

#endif


// ************************************************************************* //
