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

\*---------------------------------------------------------------------------*/

#include "regField.H"

#include "IOstreams.H"

template <typename Type>
const char* const Foam::regField<Type>::typeName("regField");
// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

template<class Type>
Foam::regField<Type>::regField
(
    const IOobject& io,
    const Field<Type>& field
)
:
    /*Todo: parent class*/(io),
    Field<Type>(field)
{
}

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class Type>
Type Foam::regField<Type>::average() const
{
    return Type(gAverage(field()));
}

template<class Type>
const Foam::Field<Type>&
Foam::regField<Type>::field() const noexcept
{
    return *this;
}

template<class Type>
Foam::Field<Type>&
Foam::regField<Type>::field() noexcept
{
    return *this;
}

template<class Type>
bool Foam::regField<Type>::/*Todo: function name */
(
    Ostream& os,
    const word& fieldDictEntry
) const
{
    Field<Type>::writeEntry(fieldDictEntry, os);

    os.check(FUNCTION_NAME);
    return os.good();
}


template<class Type>
bool Foam::regField<Type>::/*Todo: function name*/(Ostream& os) const
{
    return /*Todo: function name*/(os, "value");
}


// * * * * * * * * * * * * * * * IOstream Operators  * * * * * * * * * * * * //

template<class Type>
Foam::Ostream& Foam::operator<<
(
    Foam::Ostream& os,
    const Foam::regField<Type>& df
)
{
    df.writeData(os);

    return os;
}

// ************************************************************************* //

template class Foam::regField<Foam::scalar>;
