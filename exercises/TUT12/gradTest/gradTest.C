/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2011-2016 OpenFOAM Foundation
    Copyright (C) 2019 OpenCFD Ltd.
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

#include "fvCFD.H"
#include "cellLoopGaussGrad.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

#include "gradientFunctions.H"
#include "checkEquality.H"

int main(int argc, char *argv[])
{
    argList::addNote
    (
        "This program checks wheter the custom implemented gradient returns the same result as OpenFOAM."
    );

    #include "setRootCaseLists.H"
    #include "createTime.H"
    #include "createMesh.H"

    #include "createFields.H"

    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

    Info << "Computing gradient looping over faces\n" << endl;
    tmp<volVectorField> OFGradp(fvc::OFGrad(p));
    // Info << OFGradp().primitiveField() << "\n" << endl;

    Info << "Computing gradient looping over cells\n" << endl;
    tmp<volVectorField> myGradp(fvc::myGrad(p));
    // Info << myGradp().primitiveField() << "\n" << endl;

    Info << "Equality check: " << trueFalse[checkEquality(OFGradp, myGradp)] << endl << endl;

    Info<< "End\n" << endl;

    return 0;
}


// ************************************************************************* //
