// stream_directory.h -- what the files of the texture streamer and of the static mesh streamer have in common
//
// The directories of both streamers (the tags of their allocations are "UTextureStreamer" and "USMStreamer") begin with
// this part. All names are invented.
#ifndef CAMPAIGN_ENGINE_STREAM_DIRECTORY_H
#define CAMPAIGN_ENGINE_STREAM_DIRECTORY_H

#include "../core/containers.h"
#include "../core/fstring_inline.h"
#include "../core/map_template.h"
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

    FStreamEntry();                                 // 0x1ac4b0
    FStreamEntry(const FStreamEntry &Other);        // 0x1aec80

    friend FArchive &operator<<(FArchive &Ar, FStreamEntry &Entry);     // 0x1abff0
};

// The directory of the stream files: 0x38 bytes
class FStreamDirectory {
public:
    virtual void VirtualSlot0();                            // 0: nothing
    virtual void Reset();                                   // 1: 0x1ac730
    virtual void VirtualSlot2(FArchive &Ar, INT Option1, INT Option2);
    virtual void Serialize(FArchive &Ar);                   // 3: 0x1ac840
    virtual void VirtualSlot4();
    virtual void VirtualSlot5(INT);                         // 5: nothing

    FStreamEntry *FindEntry(const FName &Name);             // 0x1ac230
    void BuildMap();                                        // 0x1ac590

    TArray<FStreamEntry>        Entries;                    // 0x04
    TMap<FName, FStreamEntry *> Map;                        // 0x10
    INT                         Version;                    // 0x24
    INT                         SaveVersion;                // 0x28
    TArray<FString>             Files;                      // 0x2c
};

#endif // CAMPAIGN_ENGINE_STREAM_DIRECTORY_H
