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

#include "regFieldModifier.H"

#include "IOstreams.H"

namespace Foam
{
    typedef regFieldModifier<scalar> scalarRegFieldModifier;
    defineNamedTemplateTypeNameAndDebug(scalarRegFieldModifier, false);
    defineTemplateRunTimeSelectionTable(scalarRegFieldModifier, modifier);
};
// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

template<class Type>
Foam::regFieldModifier<Type>::regFieldModifier
(
    const Time& time
)
:
    timeRef_(time)
{
}

// * * * * * * * * * * * * * * * * Selectors * * * * * * * * * * * * * * * * //
template<class Type>
Foam::autoPtr<Foam::regFieldModifier<Type>> Foam::regFieldModifier<Type>::New
(
	    const word& name,
	    const Time& time
)
{
    // Find the constructor pointer for the model in the constructor table.


    //auto* ctorPtr = modifierConstructorTable(name);
	auto cstrIter = modifierConstructorTablePtr_->find(name);

    // If the constructor pointer is not found in the table.
    if (cstrIter == modifierConstructorTablePtr_->end())
    {
        FatalErrorIn (
                "Foam::regFieldModifier::New(const word&, const Time&)"
        )   << "Unknown regFieldModifier type "
                << name << nl << nl
	            << "Valid regFieldModifier are : " << endl
	            << modifierConstructorTablePtr_->sortedToc()
	            << exit(FatalError);
    }

    // Construct the model and return the autoPtr to the object.
    return autoPtr<regFieldModifier<Type>>(cstrIter()(time));
}
// ************************************************************************* //
template class Foam::regFieldModifier<Foam::scalar>;
