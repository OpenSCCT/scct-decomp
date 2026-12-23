// file_archives_release.cpp -- FArchiveFileReader::Release

typedef void *HANDLE;
typedef void *LPVOID;
typedef unsigned long DWORD;
typedef int BOOL;
typedef unsigned long SIZE_T;

extern "C" __declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE hObject);
extern "C" __declspec(dllimport) BOOL __stdcall VirtualFree(LPVOID lpAddress, SIZE_T dwSize, DWORD dwFreeType);

#define MEM_RELEASE 0x8000

class FArchiveFileReader
{
public:
    char unk_0[0x2c];
    int Pending;          // +0x2c
    char unk_30[0x10];
    HANDLE Handle;        // +0x40
    char unk_44[0x14];
    LPVOID Buffer;        // +0x58

    bool Release();
};

bool FArchiveFileReader::Release()
{
    if (Handle)
        CloseHandle(Handle);
    Handle = 0;
    if (Buffer)
    {
        VirtualFree(Buffer, 0, MEM_RELEASE);
        Buffer = 0;
    }
    return Pending == 0;
}
