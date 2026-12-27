// file_archive_serialize.cpp -- reading, seeking and flushing of the file archives
//
// The constructors and the other members are units of core/file_archives_is_drive.cpp and
// core/file_archives.cpp.

#include "file_archives.h"

extern "C" {
__declspec(dllimport) DWORD __stdcall SetFilePointer(HANDLE File, INT Distance,
    INT *DistanceHigh, DWORD Method);
__declspec(dllimport) INT __stdcall ReadFile(HANDLE File, void *Buffer, DWORD Count,
    DWORD *CountRead, void *Overlapped);
__declspec(dllimport) INT __stdcall WriteFile(HANDLE File, const void *Buffer, DWORD Count,
    DWORD *CountWritten, void *Overlapped);
}
enum { FILE_BEGIN = 0 };
#define INVALID_SET_FILE_POINTER ((DWORD)-1)

inline INT Min(INT A, INT B) { return A <= B ? A : B; }

// FArchiveFileReader::Seek
void FArchiveFileReader::Seek(INT InPos)
{
    if (SetFilePointer(Handle, InPos, 0, FILE_BEGIN) == INVALID_SET_FILE_POINTER) {
        ArIsError = 1;
        Error->Logf(L"SetFilePointer Failed %i/%i: %i %s", InPos, Size, Pos,
                    appGetSystemErrorMessage());
    }
    Pos = InPos;
    BufferBase = Pos;
    BufferCount = 0;
}

// FArchiveFileReader::Serialize: copies from the buffer; reads a large rest straight from the file
void FArchiveFileReader::Serialize(void *Data, INT Num)
{
    while (Num > 0) {
        INT Copy = Min(Num, BufferBase + BufferCount - Pos);
        if (Copy == 0) {
            if (Num >= FILE_BUFFER_SIZE) {
                INT Count = 0;
                ReadFile(Handle, Data, Num, (DWORD *)&Count, 0);
                if (Count != Num) {
                    ArIsError = 1;
                    Error->Logf(L"ReadFile failed: Count=%i Length=%i Error=%s", Count, Num,
                                appGetSystemErrorMessage());
                }
                Pos += Num;
                BufferBase += Num;
                return;
            }
            Precache(0x7fffffff);
            Copy = Min(Num, BufferBase + BufferCount - Pos);
            if (Copy <= 0) {
                ArIsError = 1;
                Error->Logf(L"ReadFile beyond EOF %i+%i/%i", Pos, Num, Size);
            }
            if (ArIsError)
                return;
        }
        appMemcpy(Data, Buffer + Pos - BufferBase, Copy);
        Pos += Copy;
        Num -= Copy;
        Data = (BYTE *)Data + Copy;
    }
}

// FArchiveFileWriter::Flush
void FArchiveFileWriter::Flush()
{
    if (BufferCount) {
        INT Result = 0;
        if (!WriteFile(Handle, Buffer, BufferCount, (DWORD *)&Result, 0)) {
            ArIsError = 1;
            Error->Logf(L"Error writing to file");
        }
    }
    BufferCount = 0;
}

// Scaffolding for the link, not part of the units.
// The constructors are recorded from core/file_archives_is_drive.cpp and core/file_archives.cpp.
extern "C" __declspec(dllimport) void *__stdcall VirtualAlloc(void *Address, DWORD Size, DWORD Type,
                                                              DWORD Protect);
FArchiveFileReader::FArchiveFileReader(HANDLE InHandle, FOutputDevice *InError, INT InSize)
    : Handle(InHandle), Error(InError), Size(InSize), Pos(0), BufferBase(0), BufferCount(0)
{
    ArIsLoading = ArIsPersistent = 1;
    Buffer = Handle ? (BYTE *)VirtualAlloc(0, Size, 0x1000, 4) : 0;
}

FArchiveFileWriter::FArchiveFileWriter(HANDLE InHandle, FOutputDevice *InError, INT InPos)
    : Handle(InHandle), Error(InError), Pos(InPos), BufferCount(0)
{
    ArIsSaving = ArIsPersistent = 1;
}

inline void *operator new(unsigned int, void *Storage) { return Storage; }
void Escape(void *);
void Driver_FileArchives(void *Storage)
{
    Escape(new (Storage) FArchiveFileReader(0, 0, 0));
    Escape(new (Storage) FArchiveFileWriter(0, 0, 0));
}

// The body follows the unit versus-vd-d4d0. Retail calls it from several places; noinline stands
// for the callers this link does not have. Never a unit of its own.

extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();
extern "C" __declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
extern "C" DWORD (__stdcall *slot_FormatMessageW)(DWORD Flags, const void *Source, DWORD Message,
    DWORD Language, TCHAR *Buffer, DWORD Size, char **Arguments);
enum { FORMAT_MESSAGE_FROM_SYSTEM = 0x1000, LANGUAGE_DEFAULT = 0x400 };

extern TCHAR appGetSystemErrorMessage_Msg[1024];

// appGetSystemErrorMessage
__declspec(noinline) const TCHAR *appGetSystemErrorMessage(INT Error)
{
    TCHAR *Msg = appGetSystemErrorMessage_Msg;
    *Msg = 0;
    if (Error == 0)
        Error = GetLastError();
    slot_FormatMessageW(FORMAT_MESSAGE_FROM_SYSTEM, 0, Error, LANGUAGE_DEFAULT, Msg, 1024, 0);
    if (wcschr(Msg, '\r'))
        *wcschr(Msg, '\r') = 0;
    if (wcschr(Msg, '\n'))
        *wcschr(Msg, '\n') = 0;
    return Msg;
}
