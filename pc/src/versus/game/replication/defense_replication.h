// defense_replication.h -- the comparison and lookup helpers of the replication lists
// of the classes in game/gadgets/defense_layout.h
#ifndef VERSUS_GAME_REPLICATION_DEFENSE_REPLICATION_H
#define VERSUS_GAME_REPLICATION_DEFENSE_REPLICATION_H

#include "../gadgets/defense_layout.h"

// Core.PackageMap; only the slot the comparisons use is named.
class UPackageMap : public UObject {
public:
    virtual ~UPackageMap();
    virtual UBOOL CanSerializeObject(UObject *Object);
};

// Engine.ActorChannel; only the byte the comparisons write is named.
class UActorChannel : public UObject {
public:
    BYTE unk_28[0x7e - 0x28];
    BYTE bActorMustStayDirty;
};

template<class T> inline T *FindObjectFast(UObject *Outer, FName Package, FName Group, FName Name,
                                           UBOOL ExactClass)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), Outer, Package, Group, Name,
                                          ExactClass);
}

inline UBOOL NEQ(DWORD A, DWORD B, UPackageMap *, UActorChannel *)
{
    return A != B;
}

// Floating-point members are compared as bits.
inline UBOOL NEQ(FLOAT &A, FLOAT &B, UPackageMap *, UActorChannel *)
{
    return *(INT *)&A != *(INT *)&B;
}

template<class T> inline UBOOL NEQ(T *A, T *B, UPackageMap *, UActorChannel *)
{
    return A != B;
}

// An object the other side cannot receive counts as changed while it is set.
inline UBOOL NEQ(UObject *A, UObject *B, UPackageMap *Map, UActorChannel *Channel)
{
    if (Map->CanSerializeObject(A))
        return A != B;
    Channel->bActorMustStayDirty = 1;
    return B != 0;
}

// Vectors and rotators are compared as bits.
inline UBOOL NEQ(FVector &A, FVector &B, UPackageMap *, UActorChannel *)
{
    return ((INT *)&A)[0] != ((INT *)&B)[0] || ((INT *)&A)[1] != ((INT *)&B)[1]
        || ((INT *)&A)[2] != ((INT *)&B)[2];
}

inline UBOOL NEQ(FRotator &A, FRotator &B, UPackageMap *, UActorChannel *)
{
    return A.Pitch != B.Pitch || A.Yaw != B.Yaw || A.Roll != B.Roll;
}

#define DOREP_ITEM(Class, Field, Changed) \
    if (Changed) { \
        static UProperty *Property_##Field = FindObjectFast<UProperty>( \
            Class::StaticClass(), NAME_None, NAME_None, NAME_##Field, 0); \
        *Ptr++ = Property_##Field->RepIndex; \
    }
#define DOREP(Class, Field) \
    DOREP_ITEM(Class, Field, NEQ(Field, ((Class *)Recent)->Field, Map, Channel))
#define DOREP_OBJECT(Class, Field) \
    DOREP_ITEM(Class, Field, \
               NEQ((UObject *)Field, (UObject *)((Class *)Recent)->Field, Map, Channel))

#endif // VERSUS_SBASE_DEFENSE_REPLICATION_H
