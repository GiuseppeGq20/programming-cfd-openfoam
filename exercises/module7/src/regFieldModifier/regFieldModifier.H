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
    Foam::regFieldModifier

Description

SourceFiles
    regFieldModifier.C

\*---------------------------------------------------------------------------*/

#ifndef Foam_regFieldModifier_H
#define Foam_regFieldModifier_H

#include "regField.H"
#include "Time.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

/*---------------------------------------------------------------------------*\
                      Class regFieldModifier Declaration
\*---------------------------------------------------------------------------*/


template<class Type>
class regFieldModifier
{
protected:
	const Time& timeRef_;

public:
    TypeName("regFieldModifier");

    declareRunTimeSelectionTable
    (
        autoPtr,
        regFieldModifier,
        modifier,
        (
			const Time& time
        ),
        (time)
    );

    //Selectors
        //- Return a pointer to the selected regFieldModifier
        static autoPtr<regFieldModifier<Type>> New(
            const word& name,
	    	const Time& time
        );
    // Constructors

        //- Construct from const Time reference
        regFieldModifier
        (
            const Time& time
        );

    //- Destructor
    virtual ~regFieldModifier() = default;


    // Member Functions

        //- Change Field values by summing the index of each element to each element.
        virtual void changeValues(word regFieldName) const = 0;
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
