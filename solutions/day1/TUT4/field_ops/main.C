#include "IOstreams.H"
#include "Random.H"
#include "Field.H"
#include "primitiveFields.H"

using namespace Foam;

int main(){

    // fields' size
    const label N = 5;

    scalarField f1(N,1);
    scalarField f2(N,1);

    // evaluate the sum of 2 field and assign the result to one of the two field

    f1 += f2; //global operator?

    // and what about
    // f1 = f1 + f2;

    // evaluate the square root of a scalarField

    const auto f3 = sqr(scalarField(N,4));

    Info << "sqr scalar field: \n" << f3 << endl;

    // create 2 scalar fields and perform an axpy , assign the result to a third field

    scalarField f4(N);
    const scalar alpha = 3.0;
    f4 = alpha * f1 + f2;
    Info << "axpy field:\n"<<f4<<endl;

    // sum the elements of a scalarField

    const scalar result = sum(labelField(N,1));
    Info << "sum: " << result << endl;

    // evaluate the L2 norm of a vector field
    const vector v(1,2,2);
    const scalar norm = Foam::sqrt(sum(magSqr(vectorField(N,v))));
    Info << "norm:\n" << norm << endl;

    return 0;
}
