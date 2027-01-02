// resource_streamers.h -- the two objects that load textures and static meshes in parts
//
// The class names are the tags of their allocations. They are no script classes. The layout is that of the
// constructors at 0x7b7f0 and 0xc4600, the other names are invented.
#ifndef CAMPAIGN_ENGINE_RESOURCE_STREAMERS_H
#define CAMPAIGN_ENGINE_RESOURCE_STREAMERS_H

#include "../core/archive.h"
#include "../core/memory_allocator.h"

class UObject;

// 0x64 bytes (table at 0x110c121c)
class UTextureStreamer {
public:
    UTextureStreamer();                                             // 0x7b7f0
    void *operator new(size_t Size) { return GMalloc->Malloc(Size, L"UTextureStreamer"); }

    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void Serialize(FArchive &Ar, INT Option1, INT Option2); // 2: 0x1b0c50

private:
    BYTE unk_4[0x60];
};

// 0x64 bytes (table at 0x110ceb70)
class USMStreamer {
public:
    USMStreamer();                                                  // 0xc4600
    void *operator new(size_t Size) { return GMalloc->Malloc(Size, L"USMStreamer"); }

    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void Serialize(FArchive &Ar, INT Option1, INT Option2); // 2: 0x1c83f0

private:
    BYTE unk_4[0x60];
};

extern UTextureStreamer *GTextureStreamer;      // 0x111fa7f4
extern USMStreamer      *GMeshStreamer;         // 0x1120a9bc

// The streamers are made when they are first asked for.
inline UTextureStreamer *GetTextureStreamer()
{
    if (!GTextureStreamer) {
        GTextureStreamer = new UTextureStreamer;
    }
    return GTextureStreamer;
}
inline USMStreamer *GetMeshStreamer()
{
    if (!GMeshStreamer) {
        GMeshStreamer = new USMStreamer;
    }
    return GMeshStreamer;
}

#endif // CAMPAIGN_ENGINE_RESOURCE_STREAMERS_H
