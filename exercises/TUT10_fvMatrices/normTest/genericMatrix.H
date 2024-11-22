// Initialize x field with random number between 0. and 1.
Random::uniformGeneratorOp<scalar> gen(0., 1.);

lduMatrix testMatrix(mesh);
scalarField& diag = testMatrix.diag();
scalarField& upper = testMatrix.upper();
scalarField& lower = testMatrix.lower();

forAll(diag, celli)
{
    diag[celli] = gen();
}

forAll(upper, facei)
{
    upper[facei] = gen();
    lower[facei] = gen();
}
