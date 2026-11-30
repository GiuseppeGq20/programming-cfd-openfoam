#ifndef TutParabolic_parabolicFixedValueFvPatchFields_H
#define TutParabolic_parabolicFixedValueFvPatchFields_H

#include "parabolicFixedValueFvPatchField.H"
#include "fvPatchFieldMacros.H"

namespace Foam
{
    makePatchTypeFieldTypedef(scalar, parabolicFixedValue);
    makePatchTypeFieldTypedef(vector, parabolicFixedValue);
}

#endif
