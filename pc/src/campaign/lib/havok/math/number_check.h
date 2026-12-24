// number_check.h -- the check behind the isOk functions of the vectors and matrices
//
// The name is invented.
#ifndef CAMPAIGN_HAVOK_NUMBER_CHECK_H
#define CAMPAIGN_HAVOK_NUMBER_CHECK_H

#include "../hk_math.h"

// Whether every number of an array is a number: the bits of the exponent are not all set.
static hkBool areNumbers(const hkReal* values, int count)
{
    for (int i = 0; i < count; i++) {
        hkReal value = values[i];
        if ((*(int*)&value & 0x7f800000) == 0x7f800000) {
            return false;
        }
    }
    return true;
}

#endif
