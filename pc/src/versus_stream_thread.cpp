// versus_stream_thread.cpp -- the thread that reads ahead for the table of open sound streams
//
// The class is not identified: the names here are invented, and follow versus_shared_table.cpp.
#include <string.h>

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef void *HANDLE;

struct OggVorbis_File;

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(void *Section);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void *Section);
__declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);
__declspec(dllimport) INT __stdcall CloseHandle(HANDLE Object);
__declspec(dllimport) INT __stdcall ReadFile(HANDLE File, void *Buffer, DWORD Size, DWORD *Read,
                                             void *Overlapped);
__declspec(dllimport) __declspec(noreturn) void __stdcall ExitThread(DWORD ExitCode);

INT __cdecl ov_clear(OggVorbis_File *File);
INT __cdecl ov_time_seek(OggVorbis_File *File, double Seconds);
long __cdecl ov_read(OggVorbis_File *File, char *Buffer, INT Length, INT BigEndian, INT WordSize,
                     INT Signed, INT *BitStream);
}

struct FCriticalSectionData;

class FCriticalLock {
public:
    void Lock() { EnterCriticalSection(Section); }
    void Unlock() { LeaveCriticalSection(Section); }

    FCriticalSectionData *Section;
};

class FScopeLock {
public:
    FScopeLock(FCriticalLock *InObject) : Object(InObject) { Object->Lock(); }
    ~FScopeLock() { Object->Unlock(); }

    FCriticalLock *Object;
};

enum EStreamType { STREAM_File, STREAM_Vorbis, STREAM_VorbisLooping };

struct FSharedItem {
    BYTE *Buffer;                       // where the next block goes
    HANDLE File;
    OggVorbis_File *Vorbis;
    INT BitStream;
    INT BlockSize;
    INT Requests;                       // blocks still to be read
    UBOOL bActive;
    UBOOL bEnded;
    INT Type;                           // EStreamType
};

class FSharedTable {
public:
    UBOOL Read(INT Index, INT Size);
    static void Close(INT Index);

    static FSharedItem *Items;
    static INT ItemCount;
    static INT ExitState;
    static FCriticalLock *Lock;
};
extern FSharedTable *GSharedTable;

inline void FSharedTable::Close(INT Index)
{
    if (Items[Index].File) {
        switch (Items[Index].Type) {
        case STREAM_File:
            CloseHandle(Items[Index].File);
            Items[Index].Vorbis = 0;
            Items[Index].File = 0;
            Items[Index].bActive = 0;
            break;
        case STREAM_Vorbis:
        case STREAM_VorbisLooping:
            if (Items[Index].Vorbis)
                ov_clear(Items[Index].Vorbis);
            Items[Index].Vorbis = 0;
            Items[Index].File = 0;
            Items[Index].bActive = 0;
            break;
        }
    }
}

// SharedTableThread: reads the blocks that are asked for until the table is told to close.
DWORD __stdcall SharedTableThread(void *Parameter)
{
    while (!FSharedTable::ExitState) {
        for (INT i = 0; i < FSharedTable::ItemCount; i++) {
            FScopeLock ScopeLock(FSharedTable::Lock);
            if (FSharedTable::Items[i].bActive && FSharedTable::Items[i].Requests) {
                GSharedTable->Read(i, FSharedTable::Items[i].BlockSize);
                FSharedTable::Items[i].Requests--;
                FSharedTable::Items[i].Buffer += FSharedTable::Items[i].BlockSize;
            }
        }
        Sleep(1);
    }
    for (INT i = 0; i < FSharedTable::ItemCount; i++) {
        FScopeLock ScopeLock(FSharedTable::Lock);
        FSharedTable::Close(i);
    }
    FSharedTable::ExitState = 2;
    ExitThread(0);
}

// FSharedTable::Read: fills one block of a stream, with silence after its end.
UBOOL FSharedTable::Read(INT Index, INT Size)
{
    INT Done = 0;
    if (Items[Index].File && Items[Index].Buffer) {
        switch (Items[Index].Type) {
        case STREAM_File: {
            DWORD BytesRead = 0;
            UBOOL Result = ReadFile(Items[Index].File, Items[Index].Buffer, Size, &BytesRead, 0);
            if (Result)
                Items[Index].Buffer += BytesRead;
            if (BytesRead != Size)
                Items[Index].bEnded = 1;
            return Result;
        }
        case STREAM_Vorbis:
        case STREAM_VorbisLooping:
            while (Done < Size) {
                INT Count = ov_read(Items[Index].Vorbis, (char *)Items[Index].Buffer + Done,
                                    Size - Done, 0, 2, 1, &Items[Index].BitStream);
                if (Count == 0) {
                    if (Items[Index].Type == STREAM_VorbisLooping) {
                        ov_time_seek(Items[Index].Vorbis, 0.0);
                    } else {
                        memset(Items[Index].Buffer + Done, 0, Size - Done);
                        Items[Index].bEnded = 1;
                        return 0;
                    }
                } else if (Count < 0) {
                    memset(Items[Index].Buffer + Done, 0, Size - Done);
                    return 0;
                } else {
                    Done += Count;
                }
            }
            return 1;
        }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Value);
void Driver_Thread()
{
    Escape(SharedTableThread);
}
