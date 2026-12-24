// static_mesh_instance.cpp -- UStaticMeshInstance and the streams of colors: what an actor keeps for its static mesh
#include "static_mesh.h"

// UStaticMeshInstance::Serialize: stores the baked colors. Those of old packages are thrown away.
void UStaticMeshInstance::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    ColorStream.Serialize(Ar, 0);
    if (Ar.GetPackageVer() < 0x49)
        ColorStream.Colors.Empty();
    if (GSaveCacheIds)
        Ar << SaveCount;
}

// FRawColorStream::VirtualSlot1: the first of the two numbers that slot 2 sets.
INT FRawColorStream::VirtualSlot1()
{
    return unk_24;
}

// FRawColorStream::VirtualSlot2: sets two numbers. What they are for is not known.
void FRawColorStream::VirtualSlot2(INT InSlot1, INT In28)
{
    unk_24 = InSlot1;
    unk_28 = In28;
}

// FStaticMeshColorStream::GetSize: the bytes of the colors, from memory or from the number that was noted.
INT FStaticMeshColorStream::GetSize()
{
    return (Colors.Num() ? Colors.ArrayMax : NumVertices) * sizeof(FColor);
}
