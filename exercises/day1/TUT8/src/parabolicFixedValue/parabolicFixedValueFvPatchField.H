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


    // Axis index (0=x, 1=y, 2=z)


public:

    // Runtime type information



    // Constructors

        // Construct from patch and internal field
        
        // Construct from patch, internal field and dictionary
        

        // Construct by mapping given patch field 
        // onto a new patch
        

        // Construct as copy
        

        // Construct and return a clone
        

        // Construct as copy setting internal field reference
        

        // Construct and return a clone setting internal field reference
        


    // Member functions

        // Update coefficients for the patch field
        

        // Write
        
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
