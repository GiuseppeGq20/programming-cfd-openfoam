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

#include "geometricFieldWriter.H"

#include "IOstreams.H"

// * * * * * * * * * * * * * * * * Constructors  * * * * * * * * * * * * * * //

//TODO: constructor

// * * * * * * * * * * * * * * * Member Functions  * * * * * * * * * * * * * //

void Foam::geometricFieldWriter::writeU() const
{
	const objectRegistry& oReg = /*TODO: pick the correct registry*/
    IOstreamOption streamOpt;
    for (objectRegistry::const_iterator iter = oReg.cbegin(); iter != oReg.cend(); ++iter)
    {
    	Info << iter.val()->name() << " name" << endl;
    	Info << iter.val()->instance() << " instance" << endl;
        if (iter.val()->name() == "U")
        {
            iter.val()->/*TODO: method used for writing regIOObjects*/(streamOpt, true);
        }
    }
}

// ************************************************************************* //
