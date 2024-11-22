#include "matrixNorms.H"

namespace Foam
{

scalar frobeniusNorm(const lduMatrix& Amat)
{
    scalar norm = 0;

    norm += sumMag(sqr(Amat.diag()));

    if(!Amat.diagonal())
    {
        if(!Amat.symmetric())
        {
            norm += sumMag(sqr(Amat.upper()));
            norm += sumMag(sqr(Amat.lower()));
        }
        else
        {
            norm += sumMag(sqr(Amat.upper()))*2;
        }
    }

    return sqrt(norm);
}


}

 
