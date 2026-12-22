// versus_sbase_devices_list_helpers.h -- the comparisons and the lookup the replication lists of
// the classes in versus_sbase_devices_layout.h use
#ifndef VERSUS_SBASE_DEVICES_LIST_HELPERS_H
#define VERSUS_SBASE_DEVICES_LIST_HELPERS_H
#include "versus_sbase_devices_layout.h"

template<class T> inline T *FindObjectFast(UObject *Outer, FName Package, FName Group, FName Name,
                                           UBOOL ExactClass)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), Outer, Package, Group, Name,
                                          ExactClass);
}

inline UBOOL NEQ(DWORD A, DWORD B)
{
    return A != B;
}

// Floating-point members are compared as bits.
inline UBOOL NEQ(FLOAT &A, FLOAT &B)
{
    return *(INT *)&A != *(INT *)&B;
}

inline UBOOL NEQ(FVector &A, FVector &B)
{
    return ((INT *)&A)[0] != ((INT *)&B)[0] || ((INT *)&A)[1] != ((INT *)&B)[1]
        || ((INT *)&A)[2] != ((INT *)&B)[2];
}

inline UBOOL NEQ(FRotator &A, FRotator &B)
{
    return A.Pitch != B.Pitch || A.Yaw != B.Yaw || A.Roll != B.Roll;
}

#define DOREP(Class, Field) \
    if (NEQ(Field, ((Class *)Recent)->Field)) { \
        static UProperty *Property_##Field = FindObjectFast<UProperty>( \
            Class::StaticClass(), NAME_None, NAME_None, NAME_##Field, 0); \
        *Ptr++ = Property_##Field->RepIndex; \
    }

#endif
