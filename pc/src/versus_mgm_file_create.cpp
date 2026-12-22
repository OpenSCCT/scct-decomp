// versus_mgm_file_create.cpp -- makes a Magma layout file object from a file name

#include "versus_magma_library.h"

// A loaded layout file, 100 bytes. Its constructor is at 0x2a6610; the name is invented.
class MgmLayoutFile {
public:
    MgmLayoutFile(const MagmaString &InName);

private:
    DWORD unk_00[25];
};

// The object whose method makes the files. The method never reads it.
class MgmFileMaker {
public:
    MgmLayoutFile *CreateFile(const char *Name);
};

// MgmFileMaker::CreateFile
MgmLayoutFile *MgmFileMaker::CreateFile(const char *Name)
{
    return new MgmLayoutFile(Name);
}
