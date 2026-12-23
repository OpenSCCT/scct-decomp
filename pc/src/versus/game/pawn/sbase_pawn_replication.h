// sbase_pawn_replication.h -- the network objects and the comparison and lookup helpers of
// ASBasePawn's replication list
#ifndef VERSUS_GAME_PAWN_SBASE_PAWN_REPLICATION_H
#define VERSUS_GAME_PAWN_SBASE_PAWN_REPLICATION_H

#include "sbase_pawn_moves.h"

// Core.PackageMap; only the slot the comparisons use is named.
class UPackageMap : public UObject {
public:
    virtual ~UPackageMap();
    virtual UBOOL CanSerializeObject(UObject *Object);
};

// Engine.NetDriver; only the member the replication list reads is named.
class UNetDriver : public UObject {
public:
    BYTE unk_28[0xf8 - 0x28];
    INT  MaxClientRate;             // name invented
};

// Engine.NetConnection; only the members the replication list reads are named.
class UNetConnection : public UObject {
public:
    BYTE        unk_28[0x30 - 0x28];
    ASPlayerController *Actor;      // name invented
    BYTE        unk_34[0x68 - 0x34];
    UNetDriver *Driver;
    BYTE        unk_6c[0xb8 - 0x6c];
    INT         QueuedBytes;        // name invented
};

#pragma pack(push, 4)
// Engine.ActorChannel; only the members the replication list uses are named.
class UActorChannel : public UObject {
public:
    UNetConnection *Connection;
    BYTE            unk_2c[0x4c - 0x2c];
    FLOAT           LastPositionTime;       // name invented
    FLOAT           LastRotationTime;       // name invented
    BYTE            unk_54[0x74 - 0x54];
    DOUBLE          LastFullUpdateTime;     // name invented
    BYTE            unk_7c[0x7e - 0x7c];
    BYTE            bActorMustStayDirty;
};
#pragma pack(pop)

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

inline UBOOL NEQ(FName &A, FName &B, UPackageMap *, UActorChannel *)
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

#endif // VERSUS_SBASE_PAWN_REPLICATION_H
