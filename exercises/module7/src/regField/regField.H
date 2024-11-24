/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2011-2016 OpenFOAM Foundation
    Copyright (C) 2015-2023 OpenCFD Ltd.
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
    Foam::regField

Description

SourceFiles
    regField.C

\*---------------------------------------------------------------------------*/

#ifndef Foam_regField_H
#define Foam_regField_H

#include "regIOobject.H"
#include "Field.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

/*---------------------------------------------------------------------------*\
                      Class regField Declaration
\*---------------------------------------------------------------------------*/

template<class Type>
class regField
:
    public regIOobject,
    public Field<Type>
{
public:

    TypeName("regField");

    // Constructors

        //- Construct from components, copy initial field content
        regField
        (
            const IOobject& io,
            const Field<Type>& field
        );

    //- Destructor
    virtual ~regField() = default;


    // Member Functions

        //- Return const-reference to the field values
        const Field<Type>& field() const noexcept;

        //- Return reference to the field values
        Field<Type>& field() noexcept;

        //- Calculate and return arithmetic average
        Type average() const;

        // Write
            bool writeData(Ostream& os, const word& fieldDictEntry) const;

            bool writeData(Ostream& os) const;
};

// Ostream Operators
    template<class Type>
    Ostream& operator<<
    (
        Ostream& os,
        const regField<Type>& df
    );

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
