// replication_compare_link.cpp -- the rotator comparison and the property lookup of the
// replication lists as link context: the original keeps one copy of each out of line, with its arguments
// in registers
#define VERSUS_VECTOR_IS_ZERO_CALLED   // the original calls the copy out of line
#include "../pawn/sbase_pawn_moves.h"

class UPackageMap;
class UActorChannel;

__declspec(noinline) inline UBOOL NEQ(FRotator &A, FRotator &B, UPackageMap *, UActorChannel *)
{
    return A.Pitch != B.Pitch || A.Yaw != B.Yaw || A.Roll != B.Roll;
}

template<class T> __declspec(noinline) T *FindObjectFast(UObject *Outer, FName Package, FName Group,
                                                       FName Name, UBOOL ExactClass)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), Outer, Package, Group, Name,
                                          ExactClass);
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_CompareRotators(FRotator *A, FRotator *B, UPackageMap *Map, UActorChannel *Channel)
{
    return NEQ(*A, *B, Map, Channel) + NEQ(B[1], A[1], Map, Channel);
}

UProperty *Driver_FindObjectFast(UObject *Outer, INT A, INT B)
{
    return FindObjectFast<UProperty>(Outer, (EName)A, (EName)B, NAME_None, 0)
        ? FindObjectFast<UProperty>(Outer, NAME_None, NAME_None, (EName)A, 0) : 0;
}
