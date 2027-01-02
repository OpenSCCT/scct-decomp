// file_manager_release.cpp -- the end of the second file manager
#include "file_manager.h"

extern FFileManager *GSecondFileManager;    // the name is invented
extern BYTE GPlatformFileManager[];         // 0x111c8bfc: the file manager that is no allocation; the name is invented

// FreeFileManager (0x3d2350): frees the second file manager when it is an object of its own. The name is invented.
void FreeFileManager()
{
    if (GSecondFileManager != GFileManager && (void *)GSecondFileManager != GPlatformFileManager)
        GMalloc->Free(GSecondFileManager);
}
