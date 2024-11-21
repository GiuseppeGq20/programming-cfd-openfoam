#include "IOstream.H"
#include "primitiveFields.H"

using namespace Foam;


template <class Type1 , class Type2 >
void saxpy
(
    Field <typename typeOfSum <Type1 , Type2 >:: type > &result ,
    const Type1 alpha ,
    const UList <Type1 > &f1 ,
    const UList <Type2 > &f2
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

template <class Type1 , class Type2 >
tmp <Field <typename typeOfSum <Type1 , Type2 >:: type >>
saxpy
(
const Type1 alpha ,
const UList <Type1 > &f1 ,
const UList <Type2 > &f2
)
{
    auto tres = tmp<Field <typename typeOfSum <Type1 , Type2 >:: type >>::New(f1.size());
    saxpy(tres.ref(),alpha,f1,f2);
    return tres;
}

int main(){

    const label N = 10;
    const scalar alpha = 2;

    scalarField f1(N,10.0);
    scalarField f2(N,10.0);

    scalarField r1 = alpha*f1 + f2;
    Info<<r1<<endl;

    auto r2 = saxpy(alpha,f1,f2);
    Info <<r2<<endl;

}