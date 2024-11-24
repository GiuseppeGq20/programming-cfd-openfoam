/*---------------------------------------------------------------------------*\
  =========                 |
  \\      /  F ield         | OpenFOAM: The Open Source CFD Toolbox
   \\    /   O peration     |
    \\  /    A nd           | www.openfoam.com
     \\/     M anipulation  |
-------------------------------------------------------------------------------
    Copyright (C) 2011-2017 OpenFOAM Foundation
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

Application
    handsOn1Foam

Description
    OpenFOAM programming course Hands-on 1

\*---------------------------------------------------------------------------*/

#include "regField.H"
#include "regFieldModifier.H"
#include "fvCFD.H"

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

int main(int argc, char *argv[])
{
    argList::addNote
    (
        "Hands-On I"
    );

    argList::addOption
	(
	    "selectModifier",
		"name of Modifier",
		"sumRegFieldModifier, subtractRegFieldModifier"
	);

    #include "setRootCaseLists.H"
    #include "createTime.H"


    // * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

    Info << "\nConstructing regField\n" << endl;
    Field<scalar> myField(20, 0.5);
    regField<scalar> myRegField
    (
        IOobject
        (
            "myField",
            runTime.timeName(),
            runTime,
            IOobject::MUST_READ,
            IOobject::AUTO_WRITE
        ),
        myField
    );

    word selectModifier = args.getOrDefault<word>("selectModifier","none");
    autoPtr<regFieldModifier<scalar>> modifierPtr = regFieldModifier<scalar>::New(selectModifier,runTime);
    regFieldModifier<scalar>& modifier = modifierPtr();

    Info<< "\nStarting time loop\n" << endl;

    while (runTime.loop())
    {
        Info<< "Time = " << runTime.timeName() << nl << endl;


        modifier.changeValues("myField");

        runTime.write();
        runTime.printExecutionTime(Info);
    }

    Info<< "End\n" << endl;

    return 0;
}


// ************************************************************************* //
