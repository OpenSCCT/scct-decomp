// windows_file_archives.cpp -- the archives for files of Windows, whose functions stand in their classes
#include "windows_file_archives.h"

// Makes the reader of an open file. The name is invented: retail has the code in the file manager.
FArchive *NewWindowsFileReader(HANDLE Handle, FOutputDevice *Error, INT Size)
{
    return new(L"WindowsFileReader") FWindowsFileReader(Handle, Error, Size);
}

// Makes the writer of an open file. The name is invented: retail has the code in the file manager.
FArchive *NewWindowsFileWriter(HANDLE Handle, FOutputDevice *Error, INT Pos)
{
    return new(L"WindowsFileWriter") FWindowsFileWriter(Handle, Error, Pos);
}
