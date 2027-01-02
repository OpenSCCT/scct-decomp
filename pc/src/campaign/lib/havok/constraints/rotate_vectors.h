// rotate_vectors.h -- turns a row of vectors
//
// The names are invented. Retail has the function inside the joints and a copy of its own at 0x55c850. The two forms
// give the same numbers; only the order of their sums differs, as it does between the two bodies of a joint in retail.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_ROTATE_VECTORS_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_ROTATE_VECTORS_H

#include "../hk_math.h"

// The form in which retail turns the vectors of body B.
__forceinline void hkRotateVectorsInline(const hkRotation& rotation, const hkVector4* in, int count, hkVector4* out)
{
    while (--count >= 0) {
        hkVector4& result = *out;
        result.setRotatedInline(rotation, *in);
        ++in;
        ++out;
    }
}

// The form in which retail turns the vectors of body A.
__forceinline void hkRotateColumnsInline(const hkRotation& rotation, const hkVector4* in, int count, hkVector4* out)
{
    for (int i = count - 1; i >= 0; --i) {
        hkVector4& result = *out;
        const hkVector4& vector = *in;
        result.setProductColumn(rotation, vector);
        ++in;
        ++out;
    }
}

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_ROTATE_VECTORS_H
