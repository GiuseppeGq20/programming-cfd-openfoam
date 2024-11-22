#include "scanFunctions.H"

namespace Foam

{

template<class Type>
tmp<Field<Type>> exclusiveSum(const List<Type>& lst)
{
    tmp<Field<Type>> tResLst(
        new Field<Type>(lst.size()+1, Zero)
    );

    Field<Type>& resLst = tResLst.ref();

    forAll(lst, i)
    {
        resLst[i+1] = resLst[i] + lst[i];
    }

    return tResLst;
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
 
