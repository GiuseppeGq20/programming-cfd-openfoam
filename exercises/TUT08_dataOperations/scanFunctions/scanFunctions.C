#include "scanFunctions.H"

namespace Foam

{

template<class Type>
tmp<Field<Type>> exclusiveSum(const List<Type>& lst)
{
    // DA VALUTARE SE LASCIARLO O MENO
    /*tmp<Field<Type>> tResLst(
        new Field<Type>(lst.size()+1, Zero)
    );*/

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
 
