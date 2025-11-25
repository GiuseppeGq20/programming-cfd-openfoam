/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2012 OpenFOAM Foundation
    Copyright (C) 2024 CINECA - Ettore Fadiga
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

\*---------------------------------------------------------------------------*/

#include "confusedFixedValueFvPatchFields.H"
#include "volMesh.H"
#include "addToRunTimeSelectionTable.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

//makePatchFields(confusedFixedValue);

template<>
const ::Foam::word confusedFixedValueFvPatchScalarField::typeName("confusedFixedValue");

fvPatchScalarField::addpatchConstructorToTable<confusedFixedValueFvPatchScalarField>
        addconfusedFixedValueFvPatchScalarFieldpatchConstructorTofvPatchScalarFieldTable_;

fvPatchScalarField::addpatchMapperConstructorToTable<confusedFixedValueFvPatchScalarField>
        addconfusedFixedValueFvPatchScalarFieldpatchMapperConstructorTofvPatchScalarFieldTable_;

fvPatchScalarField::adddictionaryConstructorToTable<confusedFixedValueFvPatchScalarField>
        addconfusedFixedValueFvPatchScalarFielddictionaryConstructorTofvPatchScalarFieldTable_;

template<>
const ::Foam::word confusedFixedValueFvPatchVectorField::typeName("confusedFixedValue");

fvPatchVectorField::addpatchConstructorToTable<confusedFixedValueFvPatchVectorField>
        addconfusedFixedValueFvPatchVectorFieldpatchConstructorTofvPatchVectorFieldTable_;

fvPatchVectorField::addpatchMapperConstructorToTable<confusedFixedValueFvPatchVectorField>
        addconfusedFixedValueFvPatchVectorFieldpatchMapperConstructorTofvPatchVectorFieldTable_;

fvPatchVectorField::adddictionaryConstructorToTable<confusedFixedValueFvPatchVectorField>
        addconfusedFixedValueFvPatchVectorFielddictionaryConstructorTofvPatchVectorFieldTable_;
// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// ************************************************************************* //
