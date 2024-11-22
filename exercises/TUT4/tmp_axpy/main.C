#include "IOstream.H"
#include "primitiveFields.H"

using namespace Foam;


template <class Type1 , class Type2 >
void axpy
(
    Field <typename typeOfSum <Type1 , Type2 >:: type > &result ,
    const Type1 alpha ,
    const UList <Type1 > &f1 ,
    const UList <Type2 > &f2
)
{
    //code here
}

template <class Type1 , class Type2 >
tmp <Field <typename typeOfSum <Type1 , Type2 >:: type >>
axpy
(
    const Type1 alpha ,
    const UList <Type1 > &f1 ,
    const UList <Type2 > &f2
)
{
    //code here
}

int main(){

    const label N = 10;
    const scalar alpha = 2;

    scalarField f1(N,10.0);
    scalarField f2(N,10.0);

    auto r1 = alpha*f1 + f2;
    Info<<r1<<endl;

    auto r2 = axpy(alpha,f1,f2);
    Info <<r2<<endl;

}
