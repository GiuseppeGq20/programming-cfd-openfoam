#include "scanFunctions.H"

namespace Foam
{

#define SCAN_FUNCTION(funcName, OP)                                  \
    template<class Type>                                             \
    tmp<Field<Type>> funcName(const List<Type>& lst)                 \
    {                                                                \
        tmp<Field<Type>> tResLst(                                    \
            new Field<Type>(lst.size()+1, Zero)                      \
        );                                                           \
        Field<Type>& resLst = tResLst.ref();                         \
        forAll(lst, i)                                               \
        {                                                            \
            resLst[i+1] = resLst[i] OP lst[i];                       \
        }                                                            \
        return tResLst;                                              \
    }

SCAN_FUNCTION(exclusiveSum, +);
SCAN_FUNCTION(exclusiveDiff, -);

}

#define makeFunctionsTemplate(Type)           \
    template Foam::tmp<Foam::Field<Type>>     \
    Foam::exclusiveSum<Type>                  \
    (                                         \
        const Foam::List<Type>&               \
    );                                        \
    template Foam::tmp<Foam::Field<Type>>     \
    Foam::exclusiveDiff<Type>                 \
    (                                         \
        const Foam::List<Type>&               \
    )                                 

makeFunctionsTemplate(Foam::scalar);
makeFunctionsTemplate(Foam::label);
 
