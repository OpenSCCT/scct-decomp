// Work item 0109: RVA 0x1b9a0.
// An FArchive subclass's operator<<(UObject*&) that tags objects reached from
// a root (it bumps a per-object counter in an owner array, sets tag flags and
// recurses into the Outer). Class names below are neutral guesses.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "object.h"


struct UnnamedOwner_1b9a0
{
    char unk_0[0xe8];
    INT *Counts;        // +0xe8, indexed by UObject::Index
};

// Neutral name: the concrete archive class is not identified.
class FArchiveTagUsed_1b9a0 : public FArchive
{
public:
    INT unk_40;
    UnnamedOwner_1b9a0 *Owner; // +0x44
    FArchive &operator<<(UObject *&Obj);
};

FArchive &FArchiveTagUsed_1b9a0::operator<<(UObject *&Obj)
{
    if (Obj && !Obj->IsPendingKill())
    {
        if (!(Obj->ObjectFlags & 0x4000) || (Obj->ObjectFlags & 4))
        {
            Owner->Counts[Obj->Index]++;
            if (!(Obj->ObjectFlags & 0x10))
            {
                Obj->ObjectFlags |= 8;
                if (!(Obj->ObjectFlags & 0x400000))
                    Obj->ObjectFlags |= 0x40000;
                if (!(Obj->ObjectFlags & 0x100000))
                    Obj->ObjectFlags |= 0x10000;
                if (!(Obj->ObjectFlags & 0x200000))
                    Obj->ObjectFlags |= 0x20000;
                UObject *Outer = Obj->Outer;
                if (Outer)
                    *this << Outer;
            }
        }
    }
    return *this;
}
