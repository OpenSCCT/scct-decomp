// start_objects.cpp -- what the global pointers of the engine point at before the program installs its own
//
// An allocator that has no memory, log devices that write nothing and an archive that stores nothing. The class
// names are invented.
#include "archive.h"
#include "memory_allocator.h"
#include "output_device.h"

// GetPackageVersion: the version that packages are saved with. The name is invented.
INT GetPackageVersion()
{
    return 124;
}

// GetPackageVersion2: always 0. The name is invented.
INT GetPackageVersion2()
{
    return 0;
}

// GetPackageVersion3: always 0. The name is invented.
INT GetPackageVersion3()
{
    return 0;
}

// The first value of GMalloc
class FNullMalloc : public FMalloc {
public:
    // Gives no memory.
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) { return 0; }
    // Gives no memory.
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) { return 0; }
    // Does nothing.
    virtual void Free(void *Original) {}
    virtual void VirtualSlot3() {}
    virtual void VirtualSlot4() {}
    virtual void VirtualSlot5() {}
    virtual void VirtualSlot6() {}
};

// The first value of GLog, 0x111c8890
class FNullLog : public FOutputDevice {
public:
    // Drops the line.
    virtual void Serialize(const TCHAR *V, EName Event) {}
};

// The first value of the pointer at 0x111c889c
class FNullSecondLog : public FOutputDevice {
public:
    // Drops the line.
    virtual void Serialize(const TCHAR *V, EName Event) {}
};

// What GNull points at for good
class FNullDevice : public FOutputDevice {
public:
    // Drops the line.
    virtual void Serialize(const TCHAR *V, EName Event) {}
};

// The first value of GError. Its base has a second virtual function, for the text of an error.
class FNullError : public FOutputDevice {
public:
    // Drops the line.
    virtual void Serialize(const TCHAR *V, EName Event) {}
    virtual void VirtualSlot1() {}
};

// Stores nothing. The pointer to it is at 0x111c8b54.
class FNullArchive : public FArchive {
public:
    // Passes for one that saves.
    FNullArchive() { ArIsSaving = 1; }
};

FNullMalloc GNullMalloc;            // 0x111c8bf8
FNullError GNullError;              // 0x111c8c00
FNullLog GNullLog;                  // 0x111c8c04
FNullSecondLog GNullSecondLog;      // 0x111c8c08
FNullDevice GNullDevice;            // 0x111c8c0c
FNullArchive GNullArchive;          // 0x111c8c10
