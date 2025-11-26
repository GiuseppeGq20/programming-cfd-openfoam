#include "IOstreams.H"
#include "Random.H"
#include "Field.H"
#include "primitiveFields.H"
#include "timer.H"

namespace Foam
{
    template<class Type1,class Type2>
    void axpy
    (
        Field<typename typeOfSum<Type1, Type2>::type> &result,
        const Type1 alpha,
        const UList<Type1> &f1,
        const UList<Type2> &f2
    )
    {
        // code here
    }
}


using namespace Foam;

int main()
{

    const label N = 100;
    const label reps = 1e3;
    Timer timer;

    // check if custom axpy implementation is faster than OpenFOAM style axpy




    return 0;
}