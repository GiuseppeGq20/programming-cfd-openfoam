#include "Field.H"

namespace Foam
{

template<class Type>
tmp<Field<Type>> exclusiveSum(const List<Type>& lst);

template<class Type>
tmp<Field<Type>> exclusiveSub(const List<Type>& lst);

}
