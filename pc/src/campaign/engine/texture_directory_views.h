// texture_directory_views.h -- the directory of a file with the texels of textures
//
// The tag of its allocation is "UTextureStreamer". The other names are those of stream_directory.h and of
// texture_stream_views.h; this header is used instead of those two.
#ifndef CAMPAIGN_ENGINE_STREAM_DIRECTORY_H
#define CAMPAIGN_ENGINE_STREAM_DIRECTORY_H

#include "../core/containers.h"
#include "../core/fstring_inline.h"
#include "../core/map_template.h"
#include "../materials/texture_object.h"
#include "../object/object.h"

// What a stream file holds for one texture or mesh: 0x38 bytes
struct FStreamEntry {
    FString Name;           // 0x00
    FString FullName;       // 0x0c
    INT     Offset;         // 0x18
    INT     Size;           // 0x1c
    INT     SaveCount;      // 0x20, of the object when the file was made
    INT     File;           // 0x24
    INT     unk_28;
    INT     unk_2c;
    INT     unk_30;
    INT     unk_34;
};

// VIEW: part of FStreamDirectory, to be joined with stream_directory.h: 0x38 bytes
class FStreamDirectory {
public:
    FStreamDirectory() : Version(0), SaveVersion(7) {}      // 0x7b680

    virtual void VirtualSlot0();                            // 0: nothing
    virtual void Reset();                                   // 1: 0x1ac730
    virtual void VirtualSlot2(FArchive &Ar, INT Option1, INT Option2);
    virtual void Serialize(FArchive &Ar);                   // 3: 0x1ac840
    virtual void EmptyNames();                              // 4: 0x7b6d0
    virtual void VirtualSlot5(INT);                         // 5: nothing

    FStreamEntry *FindEntry(const FName &Name);             // 0x1ac230

    TArray<FStreamEntry>        Entries;                    // 0x04
    TMap<FName, FStreamEntry *> Map;                        // 0x10
    INT                         Version;                    // 0x24
    INT                         SaveVersion;                // 0x28
    TArray<FString>             Files;                      // 0x2c
};

// VIEW: part of UTextureStreamer, to be joined with texture_stream_views.h: 0x64 bytes
class UTextureStreamer : public FStreamDirectory {
public:
    UTextureStreamer();                                     // 0x7b7f0
    void *operator new(size_t Size) { return GMalloc->Malloc(Size, L"UTextureStreamer"); }

    virtual void Reset();                                   // 1: 0x7b880
    virtual void VirtualSlot2(FArchive &Ar, INT Option1, INT Option2);      // 2: 0x1b0c50
    virtual void Serialize(FArchive &Ar);                   // 3: 0x7b9c0

    TMap<FName, UTexture *>      Textures;                  // 0x38
    TArray<TArray<FName> >       ZoneNames;                 // 0x4c
    TArray<TArray<UTexture *> >  ZoneTextures;              // 0x58
};

typedef TMapBase<FName, UTexture *> FTextureMap;

extern UTextureStreamer *GTextureStreamer;                  // 0x111fa7f4

// The directory is made when it is first asked for.
inline UTextureStreamer *GetTextureStreamer()
{
    if (!GTextureStreamer)
        GTextureStreamer = new UTextureStreamer;
    return GTextureStreamer;
}

#endif // CAMPAIGN_ENGINE_STREAM_DIRECTORY_H
