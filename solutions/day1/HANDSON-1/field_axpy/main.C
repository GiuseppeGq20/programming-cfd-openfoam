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
        // Check fields have same size
        checkFields(result, f1, f2, "f1 = f1 & f2");
        
        typedef typename typeOfSum<Type1, Type2>::type resultType;

        resultType* const __restrict__ frp = result.begin();
        const Type1* const __restrict__ f1p = f1.cbegin();
        const Type2* const __restrict__ f2p = f2.cbegin();

        const label loop_len = f1.size();

        for (label i = 0; i < loop_len; ++i)
        {
            frp[i] = alpha*f1p[i] + f2p[i];
        }
    }
}


using namespace Foam;

int main()
{

    const label N = 100;
    const label reps = 1e3;
    Timer timer;
    // check if custom axpy implementation is faster than OpenFOAM style axpy

    scalarField f1(N);
    scalarField f2(N);
    scalarField f3(N);
    const scalar alpha = 3.0;
    scalar time_axpy{};

    timer.start();
    for (size_t i = 0; i < reps; i++)
    {
        f3 = alpha * f1 + f2;
    }
    time_axpy = timer.seconds();
    Info << " Time OpenFoam axpy: "<< time_axpy << " [s]" << endl; 

    timer.start();
    for (size_t i = 0; i < reps; i++)
    {
        axpy(f3,alpha,f1,f2);
    }
    time_axpy = timer.seconds();
    
    Info << " Time OpenFoam axpy: "<< time_axpy << " [s]" << endl; 


    return 0;
}