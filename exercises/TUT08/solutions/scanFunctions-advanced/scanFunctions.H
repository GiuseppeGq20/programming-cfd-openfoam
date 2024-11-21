#include "Field.H"

namespace Foam
{

template<class Type>
tmp<Field<Type>> exclusiveSum(const List<Type>& lst);

template<class Type>
tmp<Field<Type>> exclusiveDiff(const List<Type>& lst);

}
