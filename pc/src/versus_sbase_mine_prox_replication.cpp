// versus_sbase_mine_prox_replication.cpp -- replication list of the proximity mine
#include "versus_sbase_mine_types.h"

// Core.PackageMap; only the slot the comparison uses is named.
class UPackageMap : public UObject {
public:
    virtual ~UPackageMap();
    virtual UBOOL CanSerializeObject(UObject *Object);
};

// Engine.ActorChannel; only the byte the comparison writes is named.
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

// An object the other side cannot receive counts as changed while it is set.
inline UBOOL NEQ(UObject *A, UObject *B, UPackageMap *Map, UActorChannel *Channel)
{
    if (Map->CanSerializeObject(A))
        return A != B;
    Channel->bActorMustStayDirty = 1;
    return B != 0;
}

#define DOREP_OBJECT(Class, Field) \
    if (NEQ((UObject *)Field, (UObject *)((Class *)Recent)->Field, Map, Channel)) { \
        static UProperty *Property_##Field = FindObjectFast<UProperty>( \
            Class::StaticClass(), NAME_None, NAME_None, NAME_##Field, 0); \
        *Ptr++ = Property_##Field->RepIndex; \
    }

// ASMineProx::GetOptimizedRepList
INT *ASMineProx::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel)
{
    if (Role == ROLE_Authority) {
        DOREP_OBJECT(ASMineProx, CurrentSkin);
    }
    return Ptr;
}
