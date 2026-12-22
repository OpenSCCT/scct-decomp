// versus_sbase_noise_replication_lists.cpp -- replication lists of the noise maker and the fire
// trace of SBase
#include "versus_sbase_effect_projectiles.h"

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

// Vectors are compared as bits.
inline UBOOL NEQ(FVector &A, FVector &B)
{
    return ((INT *)&A)[0] != ((INT *)&B)[0] || ((INT *)&A)[1] != ((INT *)&B)[1]
        || ((INT *)&A)[2] != ((INT *)&B)[2];
}

#define DOREP(Class, Field) \
    if (NEQ(Field, ((Class *)Recent)->Field)) { \
        static UProperty *Property_##Field = FindObjectFast<UProperty>( \
            Class::StaticClass(), NAME_None, NAME_None, NAME_##Field, 0); \
        *Ptr++ = Property_##Field->RepIndex; \
    }

// ASFireTrace::GetOptimizedRepList
INT *ASFireTrace::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                      UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (StaticClass()->ClassCastFlags & CLASS_NativeReplication) {
        if (Role == ROLE_Authority) {
            DOREP(ASFireTrace, ImpactLoc);
        }
    }
    return Ptr;
}

// ASNotifyNoise::GetOptimizedRepList
INT *ASNotifyNoise::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                        UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if (Role == ROLE_Authority) {
        DOREP(ASNotifyNoise, bEnabled);
    }
    return Ptr;
}
