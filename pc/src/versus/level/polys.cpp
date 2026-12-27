// polys.cpp -- saving and loading a UPolys
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../core/app_memzero.h"
#include "../core/archive.h"
#include "../math/core_math.h"
#include "poly.h"
#include "../core/containers.h"
#include "../core/array_clear.h"
#include "../core/array_count.h"
#include "../core/array_add_zeroed.h"

FArchive &SerializeShape_1077c0(FArchive &Ar, FPoly *Shape);

class UPolys : public UObject {
public:
    void Serialize(FArchive &Ar);

    TArray<FPoly> Element;
    UObject *Owner;
};

// UPolys::Serialize
void UPolys::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (!Ar.IsTrans()) {
        Element.CountBytes(Ar);
        INT Count = Element.Num();
        INT Room = Count;
        Ar << Count << Room;
        if (Ar.IsLoading()) {
            Element.Empty(Count);
            Element.AddZeroed(Count);
        }
        for (INT i = 0; i < Element.Num(); i++)
            SerializeShape_1077c0(Ar, &Element(i));
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_PolysSerialize(UPolys *Polys, FArchive &Ar)
{
    UPolys Object;                  // its virtual table refers to Serialize
    Escape(&Object);
}
