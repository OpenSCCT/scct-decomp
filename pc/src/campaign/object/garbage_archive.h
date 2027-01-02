// garbage_archive.h -- the archive with which garbage collection finds the objects that are still in use
#ifndef CAMPAIGN_OBJECT_GARBAGE_ARCHIVE_H
#define CAMPAIGN_OBJECT_GARBAGE_ARCHIVE_H

#include "../core/archive.h"

extern INT GGarbageRefCount;            // 0x11312040

// Everything that an object serializes into it is in use. Table at 0x11132878. The name is that of Versus.
class FArchiveTagUsed : public FArchive {
public:
    FArchiveTagUsed();                          // 0x3d93b0
    FArchive &operator<<(UObject *&Object);     // 0x3d9480
    FArchive &operator<<(FName &Name);           // 0x3d94f0

    UObject *Context;                   // the object that is being serialized; the name is invented
};

#endif // CAMPAIGN_OBJECT_GARBAGE_ARCHIVE_H
