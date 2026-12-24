// color_stream.cpp -- FRawColorStream: colors as a vertex buffer
#include "../mesh/static_mesh.h"

// FRawColorStream::GetRevision: grows whenever the colors change.
INT FRawColorStream::GetRevision()
{
    return Revision;
}

// FRawColorStream::GetStride: the bytes of one color.
INT FRawColorStream::GetStride()
{
    return sizeof(FColor);
}

// FRawColorStream::GetSize: the bytes of all colors, from memory or from the size that was noted.
INT FRawColorStream::GetSize()
{
    if (Colors.Num())
        return Colors.Num() * sizeof(FColor);
    return unk_28;
}

// FRawColorStream::GetStreamData: copies some of the colors into a buffer of the device.
void FRawColorStream::GetStreamData(void *Dest, INT First, INT Count)
{
    appMemcpy(Dest, &Colors(First), Count * sizeof(FColor));
}

// FRawColorStream::GetRawStreamData: where the colors lie in memory.
void FRawColorStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Colors(FirstVertex);
}

// FRawColorStream::FRawColorStream
FRawColorStream::FRawColorStream()
{
    CacheId = MakeCacheID(GNextStaticMeshCacheId, CID_StaticMeshStream);
    Revision = 0;
    unk_24 = 0;
    unk_28 = 0;
}

// FRawColorStream::Serialize: stores the colors. Where the device alone needs them, GLoadToDevice tells the array to
// skip the memory.
void FRawColorStream::Serialize(FArchive &Ar, UBOOL bKeepOnDevice)
{
    UBOOL OldLoadToDevice = GLoadToDevice;
    UBOOL bToDevice = 0;
    if (Ar.IsLoading() && bKeepOnDevice && GDeviceCanLoad)
        bToDevice = 1;
    if (GSaveCacheIds)
        Ar.Serialize(&CacheId, sizeof(CacheId));
    GLoadToDevice = bToDevice;
    Ar << Colors;
    GLoadToDevice = OldLoadToDevice;
    Ar << Revision;
}
