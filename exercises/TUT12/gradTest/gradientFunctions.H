// ************************************************************************* //

namespace Foam
{

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

namespace fvc
{

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

// This function wraps the OpenFOAM implementation of GaussGrad
tmp<volVectorField>
OFGrad
(
    const volScalarField& ssf
)
{
    fv::gaussGrad<scalar> OFGaussGrad(ssf.mesh());
    return OFGaussGrad.calcGrad(ssf, "OFGrad(" + ssf.name() + ')');
}

// This function wraps the custom implementation of GaussGrad looping over cells
tmp<volVectorField>
myGrad
(
    const volScalarField& ssf
)
{
    fv::cellLoopGaussGrad<scalar> myGaussGrad(ssf.mesh());
    return myGaussGrad.calcGrad(ssf, "myGrad(" + ssf.name() + ')');
}

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace fvc

// * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * * //

} // End namespace Foam

// ************************************************************************* //


