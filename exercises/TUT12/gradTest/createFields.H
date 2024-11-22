Info<< "Reading field p\n" << endl;
volScalarField p
(
    IOobject
    (
        "p",
        runTime.timeName(),
        mesh,
        IOobject::MUST_READ,
        IOobject::AUTO_WRITE
    ),
    mesh
);

// Initialize x field with random number between 0. and 1.
Random::uniformGeneratorOp<scalar> gen(-1., 1.);

Info<< "Randomising field p\n" << endl;
forAll(p.primitiveField(), celli)
{
    *const_cast<scalar*>(&(p.primitiveField().cdata()[celli])) = gen();
}
forAll(p.boundaryField(), patchi)
{
    forAll(p.boundaryField()[patchi], facei)
    {
        *const_cast<scalar*>(&(p.boundaryField()[patchi].cdata()[facei])) = gen();
    }
}

