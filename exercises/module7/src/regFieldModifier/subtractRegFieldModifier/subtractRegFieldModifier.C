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

#include "subtractRegFieldModifier.H"
#include "regField.H"
#include "IOstreams.H"
#include "addToRunTimeSelectionTable.H"

namespace Foam
{
    typedef subtractRegFieldModifier<scalar> scalarSubtractRegFieldModifier;
    typedef regFieldModifier<scalar> scalarRegFieldModifier;
    defineNamedTemplateTypeNameAndDebug(scalarSubtractRegFieldModifier, false);
    addToRunTimeSelectionTable(scalarRegFieldModifier,scalarSubtractRegFieldModifier,modifier);
};
// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

template<class Type>
Foam::subtractRegFieldModifier<Type>::subtractRegFieldModifier
(
    const Time& time
)
:
    regFieldModifier<Type>(time)
{
}

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

template<class Type>
void Foam::subtractRegFieldModifier<Type>::changeValues(word regFieldName) const
{
	regField<Type>& myField(this->timeRef_.template lookupObjectRef<regField<Type>>(regFieldName));
	Info << regFieldName << " average before change " << myField.average() << endl;
	for (label a = 0; a<myField.size(); a++)
	{
	    myField.field()[a] -= a;
	}
	Info << regFieldName << " average after change " << myField.average() << endl;
}

// ************************************************************************* //
