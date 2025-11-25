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

#include "parabolicFixedValueFvPatchField.H"
#include "volFields.H"
#include "addToRunTimeSelectionTable.H"

namespace Foam
{

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

template<class Type>
parabolicFixedValueFvPatchField<Type>::parabolicFixedValueFvPatchField
(
    const fvPatch& p,
    const DimensionedField<Type, volMesh>& iF
)
:
    fixedValueFvPatchField<Type>(p, iF),
    Umax_(1.0), // Default value
    axis_(1)    // Default value (y-axis)
{}


template<class Type>
parabolicFixedValueFvPatchField<Type>::parabolicFixedValueFvPatchField
(
    const fvPatch& p,
    const DimensionedField<Type, volMesh>& iF,
    const dictionary& dict
)
:
    fixedValueFvPatchField<Type>(p, iF, dict),
    // Read parameters here
    Umax_(dict.lookupOrDefault<scalar>("Umax", 1.0)),
    axis_(dict.lookupOrDefault<label>("axis", 1))
{}


template<class Type>
parabolicFixedValueFvPatchField<Type>::parabolicFixedValueFvPatchField
(
    const parabolicFixedValueFvPatchField<Type>& ptf,
    const fvPatch& p,
    const DimensionedField<Type, volMesh>& iF,
    const fvPatchFieldMapper& mapper
)
:
    fixedValueFvPatchField<Type>(ptf, p, iF, mapper),
    Umax_(ptf.Umax_),
    axis_(ptf.axis_)
{}


template<class Type>
parabolicFixedValueFvPatchField<Type>::parabolicFixedValueFvPatchField
(
    const parabolicFixedValueFvPatchField<Type>& ptf
)
:
    fixedValueFvPatchField<Type>(ptf),
    Umax_(ptf.Umax_),
    axis_(ptf.axis_)
{}


template<class Type>
parabolicFixedValueFvPatchField<Type>::parabolicFixedValueFvPatchField
(
    const parabolicFixedValueFvPatchField<Type>& ptf,
    const DimensionedField<Type, volMesh>& iF
)
:
    fixedValueFvPatchField<Type>(ptf, iF),
    Umax_(ptf.Umax_),
    axis_(ptf.axis_)
{}


// * * * * * * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * * * * * * * * //

template<>
void parabolicFixedValueFvPatchField<scalar>::updateCoeffs()
{
    if (this->updated())
    {
        return;
    }

    // Use member variables.
    
    const vectorField& Cf = this->patch().Cf();
    scalar minC = GREAT, maxC = -GREAT;
    
    forAll(Cf, i)
    {
        scalar v = Cf[i].component(axis_);
        minC = min(minC, v);
        maxC = max(maxC, v);
    }
    scalar range = maxC - minC;

    Field<scalar> newValues(this->patchInternalField());
    
    forAll(newValues, i)
    {
        scalar coord = Cf[i].component(axis_);
        scalar r = (range > VSMALL) ? (coord - minC)/range : 0.5;
        scalar profile = 4.0*r*(1.0 - r);
        
        // Use member variable Umax_
        newValues[i] = Umax_ * profile;
    }

    this->operator==(newValues);
    fixedValueFvPatchField<scalar>::updateCoeffs();
}


template<>
void parabolicFixedValueFvPatchField<vector>::updateCoeffs()
{
    if (this->updated())
    {
        return;
    }

    const vectorField& Cf = this->patch().Cf();
    scalar minC = GREAT, maxC = -GREAT;
    
    forAll(Cf, i)
    {
        scalar v = Cf[i].component(axis_);
        minC = min(minC, v);
        maxC = max(maxC, v);
    }
    scalar range = maxC - minC;

    vector dir(0, 1, 0);

    // Capture the tmp object explicitly to keep it alive
    tmp<Field<vector>> tInternalField = this->patchInternalField();

    // Now it is safe to reference the data inside it
    const Field<vector>& internalField = tInternalField();

    if (internalField.size())
    {
        dir = vector(internalField[0]);
    } 

    scalar magDir = mag(dir);
    if (magDir < VSMALL)
    {
        dir = vector(0, 1, 0);
        magDir = 1.0;
    }
    dir /= magDir; 

    Field<vector> newValues(internalField);
    forAll(newValues, i)
    {
        scalar coord = Cf[i].component(axis_);
        scalar r = (range > VSMALL) ? (coord - minC)/range : 0.5;
        scalar profile = 4.0*r*(1.0 - r);
        
        newValues[i] = dir * (Umax_ * profile);
    }

    this->operator==(newValues);
    fixedValueFvPatchField<vector>::updateCoeffs();
}


template<class Type>
void parabolicFixedValueFvPatchField<Type>::write(Ostream& os) const
{
    fvPatchField<Type>::write(os);
    
    // Must write the custom coefficients 
    // so OpenFOAM can read them back when
    // the simulation is restarted.
    os.writeEntry("Umax", Umax_);
    os.writeEntry("axis", axis_);
    
    fvPatchField<Type>::writeValueEntry(os);
}

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

template class parabolicFixedValueFvPatchField<scalar>;
template class parabolicFixedValueFvPatchField<vector>;

} // End namespace Foam

