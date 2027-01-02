// soft_body_link_array.cpp -- how the links of a soft body are stored
#include "../core/compiled_out_check.h"
#include "soft_body.h"

// operator<< of TArray<FESBLink>: the number of links and then the links. The body is that of core/array_archive.h with
// assertions, which here decide that the helpers of the loading branch stay calls.
template<> FArchive &operator<<(FArchive &Ar, TArray<FESBLink> &Array)
{
    check(Array.ArrayNum >= 0);
    check(Array.ArrayMax >= Array.ArrayNum);
    check(Array.ArrayMax >= 0);
    Array.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        check(!Ar.IsSaving());
        Ar << *(FCompactIndex *)&NewNum;
        Array.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << *new (Array) FESBLink;
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++)
            Ar << Array(i);
    }
    return Ar;
}
