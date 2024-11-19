#include "matrixNorms.H"

namespace Foam
{

scalar frobeniusNorm(const lduMatrix& Amat)
{
    scalar norm = 0;

    norm += sumMag(sqr(Amat.diag()));

    if(!Amat.diagonal())
    {
        norm += sumMag(sqr(Amat.upper()));

        if(!Amat.symmetric())
        {
            norm += sumMag(sqr(Amat.lower()));
        }
    }

    return sqrt(norm);
}


}

 
