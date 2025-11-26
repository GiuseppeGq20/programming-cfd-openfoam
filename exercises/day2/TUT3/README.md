# Programming CFD in OpenFOAM - Tutorial 11

## Description
Implement the momentum conservation equation using fvm and fvc operators

## Usage
* Implement the momentum conservation equation in myicoFoam/myicoFoam.C
* Compile the executable by launching wmake in myicoFoam
* Test your implementation by launching myicoFoam in the ../../tutorials/cavity3D folder
* Compare the initial residuals with the OpenFOAM ones, by setting tne number of iterations for p to zero in ../../tutorials/cavity3D/system/fvSolution and launching icoFoam

## Hints
* Check which operators you need to recreate the equation presented in the slides
* Check what input arguments these schemes require
* Check which fields are available in myicoFoam/createFields.H
* The equation should be in the form LHS1 + LHS2 + ... == RHS

## Authors and acknowledgment
- Tommaso Zanelli

## Disclaimer
This offering is not approved or endorsed by OpenCFD® Limited, the producer of the OpenFOAM® software and owner of the OPENFOAM® and OpenCFD® trade marks

