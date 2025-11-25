/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2012-2016 OpenFOAM Foundation
    Copyright (C) 2025 CINECA - Alessio Piccolo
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

Class
    Foam::parabolicFixedValueFvPatchField

SourceFiles
    parabolicFixedValueFvPatchField.C

\*---------------------------------------------------------------------------*/

#ifndef parabolicFixedValueFvPatchField_H
#define parabolicFixedValueFvPatchField_H

#include "fixedValueFvPatchFields.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

/*---------------------------------------------------------------------------*\
                  Class parabolicFixedValueFvPatchField Declaration
\*---------------------------------------------------------------------------*/

template<class Type>
class parabolicFixedValueFvPatchField
:
    public fixedValueFvPatchField<Type>
{

    private:

    // Maximum velocity magnitude (read from dictionary)
    scalar Umax_;

    // Axis index (0=x, 1=y, 2=z)
    label axis_;

public:

    // Runtime type information
    TypeName("parabolicFixedValue");


    // Constructors

        // Construct from patch and internal field
        parabolicFixedValueFvPatchField
        (
            const fvPatch&,
            const DimensionedField<Type, volMesh>&
        );

        // Construct from patch, internal field and dictionary
        parabolicFixedValueFvPatchField
        (
            const fvPatch&,
            const DimensionedField<Type, volMesh>&,
            const dictionary&
        );

        // Construct by mapping given patch field 
        // onto a new patch
        parabolicFixedValueFvPatchField
        (
            const parabolicFixedValueFvPatchField<Type>&,
            const fvPatch&,
            const DimensionedField<Type, volMesh>&,
            const fvPatchFieldMapper&
        );

        // Construct as copy
        parabolicFixedValueFvPatchField
        (
            const parabolicFixedValueFvPatchField<Type>&
        );

        // Construct and return a clone
        virtual tmp<fvPatchField<Type>> clone() const
        {
            return tmp<fvPatchField<Type>>
            (
                new parabolicFixedValueFvPatchField<Type>(*this)
            );
        }

        // Construct as copy setting internal field reference
        parabolicFixedValueFvPatchField
        (
            const parabolicFixedValueFvPatchField<Type>&,
            const DimensionedField<Type, volMesh>&
        );

        // Construct and return a clone setting internal field reference
        virtual tmp<fvPatchField<Type>> clone
        (
            const DimensionedField<Type, volMesh>& iF
        ) const
        {
            return tmp<fvPatchField<Type>>
            (
                new parabolicFixedValueFvPatchField<Type>(*this, iF)
            );
        }


    // Member functions

        // Update coefficients for the patch field
        virtual void updateCoeffs();

        // Write
        virtual void write(Ostream&) const;
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#ifdef NoRepository
    #include "parabolicFixedValueFvPatchField.C"
#endif

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
