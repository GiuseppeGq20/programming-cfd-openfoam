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
    Foam::geometricFieldWriter

Description

SourceFiles
    geometricFieldWriter.C

\*---------------------------------------------------------------------------*/

#ifndef Foam_geometricFieldWriter_H
#define Foam_geometricFieldWriter_H

#include "GeometricFields.H"
#include "Time.H"
#include "fvMesh.H"
#include "objectRegistry.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace Foam
{

/*---------------------------------------------------------------------------*\
                      Class geometricFieldWriter Declaration
\*---------------------------------------------------------------------------*/

class geometricFieldWriter
{
private:
	const fvMesh& meshRef_;
	const Time& timeRef_;

public:

    // Constructors

        //- Construct from fvMesh const reference
        geometricFieldWriter
        (
            const fvMesh& mesh
        );

    //- Destructor
    virtual ~geometricFieldWriter() = default;


    // Member Functions

        //- Dummy velocity writer
        void writeU() const;
};


// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#endif

// ************************************************************************* //
