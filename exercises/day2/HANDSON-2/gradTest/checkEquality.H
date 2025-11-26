const char* trueFalse[] = {"False", "True"};

bool checkEquality(tmp<volVectorField> fld1, tmp<volVectorField> fld2)
{
    bool test = false;
    scalar tol = 1e-15;
    if(!test)
    {
        scalar avgDiffMag = sumMag(fld1().primitiveField() - fld2().primitiveField())/fld1().size();
        if(avgDiffMag < tol)
        {
            test = true;
        }
    }
    return test;
}

