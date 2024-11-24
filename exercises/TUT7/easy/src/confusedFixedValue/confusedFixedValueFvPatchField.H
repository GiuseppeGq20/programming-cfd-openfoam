/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2012-2016 OpenFOAM Foundation
    Copyright (C) 2024 CINECA - Ettore Fadiga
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
    Foam::confusedFixedValueFvPatchField

SourceFiles
    confusedFixedValueFvPatchField.C

\*---------------------------------------------------------------------------*/

#ifndef confusedFixedValueFvPatchField_H
#define confusedFixedValueFvPatchField_H

#include "fixedValueFvPatchFields.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

/*---------------------------------------------------------------------------*\
                  Class confusedFixedValueFvPatchField Declaration
\*---------------------------------------------------------------------------*/

template<class Type>
class confusedFixedValueFvPatchField
:
    public /*Todo: parent class*/
{

public:

    //- Runtime type information
    /*TODO:runtime selection macro*/("confusedFixedValue");


    // Constructors

        //- Construct from patch and internal field
        confusedFixedValueFvPatchField
        (
            const fvPatch&,
            const /*TODO:missing argument*/<Type, volMesh>&
        );

        //- Construct from patch, internal field and dictionary
        confusedFixedValueFvPatchField
        (
            const fvPatch&,
            const /*TODO:missing argument*/<Type, volMesh>&,
            const dictionary&
        );

        //- Construct by mapping given fixedMeanFvPatchField
        //  onto a new patch
        confusedFixedValueFvPatchField
        (
            const confusedFixedValueFvPatchField<Type>&,
            const fvPatch&,
            const /*TODO:missing argument*/<Type, volMesh>&,
            const fvPatchFieldMapper&
        );

        //- Construct as copy
        confusedFixedValueFvPatchField
        (
            const confusedFixedValueFvPatchField<Type>&
        );

        //- Construct and return a clone
        virtual tmp<fvPatchField<Type>> clone() const
        {
            return tmp<fvPatchField<Type>>
            (
                new confusedFixedValueFvPatchField<Type>(*this)
            );
        }

        //- Construct as copy setting internal field reference
        confusedFixedValueFvPatchField
        (
            const confusedFixedValueFvPatchField<Type>&,
            const DimensionedField<Type, volMesh>&
        );

        //- Construct and return a clone setting internal field reference
        virtual tmp<fvPatchField<Type>> clone
        (
            const DimensionedField<Type, volMesh>& iF
        ) const
        {
            return tmp<fvPatchField<Type>>
            (
                new confusedFixedValueFvPatchField<Type>(*this, iF)
            );
        }


    // Member functions

        //- Update the coefficients associated with the patch field
        virtual void /*TODO: what we need to overload in this case?*/

        //- Write
        virtual void write(Ostream&) const;
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#ifdef NoRepository
    #include "confusedFixedValueFvPatchField.C"
#endif

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
