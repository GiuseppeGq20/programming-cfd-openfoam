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

fvScalarMatrix testMatrix(p, p.dimensions());
scalarField& diag = testMatrix.diag();
diag = testMatrix.psi();
scalarField& upper = testMatrix.upper();
scalarField& lower = testMatrix.lower();
const labelList& owner = testMatrix.lduAddr().lowerAddr();
const labelList& neigh = testMatrix.lduAddr().upperAddr();

const label nIntFaces = owner.size();

for(label facei=0; facei<nIntFaces; ++facei)
{
    upper[facei] = (diag[owner[facei]] + diag[neigh[facei]])/2;
    lower[facei] = (diag[owner[facei]] - diag[neigh[facei]])/2;
}
