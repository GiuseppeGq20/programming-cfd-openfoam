# Programming CFD in OpenFOAM - Tutorial 12

## Description
Implement a variant of the gaussGrad scheme which loops over cells instead of faces

## Usage

* Implement the scheme in cellLoopGaussGrad/cellLoopGaussGrad.C, inside function gradf
* Compile the library by launching wmake in cellLoopGaussGrad
* Compile the test executable by launching wmake in gradTest
* Test your implementation against the OpenFOAM one by launching gradTest in the ../../tutorials/cavity3D folder

## Authors and acknowledgment
- Tommaso Zanelli

## Disclaimer
This offering is not approved or endorsed by OpenCFD® Limited, the producer of the OpenFOAM® software and owner of the OPENFOAM® and OpenCFD® trade marks

