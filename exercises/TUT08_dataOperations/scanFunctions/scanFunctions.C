#include "scanFunctions.H"

namespace Foam

{

template<class Type>
tmp<Field<Type>> exclusiveSum(const List<Type>& lst)
{

    /* IMPLEMENTATION */

}

}

#define makeFunctionsTemplate(Type)           \
    template Foam::tmp<Foam::Field<Type>>     \
    Foam::exclusiveSum<Type>                  \
    (                                         \
        const Foam::List<Type>&               \
    )                                 

makeFunctionsTemplate(Foam::scalar);
makeFunctionsTemplate(Foam::label);
 
