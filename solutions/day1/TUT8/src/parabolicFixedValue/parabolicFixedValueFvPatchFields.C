/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2012 OpenFOAM Foundation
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

#include "parabolicFixedValueFvPatchFields.H"
#include "volMesh.H"
#include "addToRunTimeSelectionTable.H"

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

namespace Foam
{

// * * * * * * * * * * * * * * Static Data Members * * * * * * * * * * * * * //

template<>
const ::Foam::word parabolicFixedValueFvPatchScalarField::typeName("parabolicFixedValue");

fvPatchScalarField::addpatchConstructorToTable<parabolicFixedValueFvPatchScalarField>
        addparabolicFixedValueFvPatchScalarFieldpatchConstructorTofvPatchScalarFieldTable_;

fvPatchScalarField::addpatchMapperConstructorToTable<parabolicFixedValueFvPatchScalarField>
        addparabolicFixedValueFvPatchScalarFieldpatchMapperConstructorTofvPatchScalarFieldTable_;

fvPatchScalarField::adddictionaryConstructorToTable<parabolicFixedValueFvPatchScalarField>
        addparabolicFixedValueFvPatchScalarFielddictionaryConstructorTofvPatchScalarFieldTable_;


template<>
const ::Foam::word parabolicFixedValueFvPatchVectorField::typeName("parabolicFixedValue");

fvPatchVectorField::addpatchConstructorToTable<parabolicFixedValueFvPatchVectorField>
        addparabolicFixedValueFvPatchVectorFieldpatchConstructorTofvPatchVectorFieldTable_;

fvPatchVectorField::addpatchMapperConstructorToTable<parabolicFixedValueFvPatchVectorField>
        addparabolicFixedValueFvPatchVectorFieldpatchMapperConstructorTofvPatchVectorFieldTable_;

fvPatchVectorField::adddictionaryConstructorToTable<parabolicFixedValueFvPatchVectorField>
        addparabolicFixedValueFvPatchVectorFielddictionaryConstructorTofvPatchVectorFieldTable_;

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// ************************************************************************* //
