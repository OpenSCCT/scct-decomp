// save_archives.h -- the archives that mark what goes into a package, and the package that is being saved
//
// The class names are those of Versus, where they are unproved.
#ifndef CAMPAIGN_OBJECT_SAVE_ARCHIVES_H
#define CAMPAIGN_OBJECT_SAVE_ARCHIVES_H

#include "linker.h"
#include "object_flags.h"

extern ULinkerSave *GTempSave;          // 0x1130dfd8

// Marks every object below an outer object as an export. Table at 0x111324a0.
class FArchiveSaveTagExports : public FArchive {
public:
    FArchiveSaveTagExports(UObject *InOuter);               // 0x3d6d40
    FArchive &operator<<(UObject *&Object);                 // 0x3d7d90

    UObject *Outer;                     // 0x3c
};

// Counts how often an export uses an object or a name, and marks them as imports. Table at 0x111324ec.
class FArchiveSaveTagImports : public FArchive {
public:
    FArchiveSaveTagImports(ULinkerSave *InLinker, DWORD InContextFlags);    // 0x3d6e70
    FArchive &operator<<(UObject *&Object);                 // 0x3d7e90
    FArchive &operator<<(FName &Name);                      // 0x3d7f50

    DWORD ContextFlags;                 // 0x3c
    ULinkerSave *Linker;                // 0x40
};

#endif // CAMPAIGN_OBJECT_SAVE_ARCHIVES_H
