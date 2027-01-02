// windows_file_archives.h -- the archives that read and write files of Windows
//
// The names of the classes follow the tags of their memory, L"WindowsFileReader" and L"WindowsFileWriter". The
// functions stand in the classes: retail has them behind the functions that call them.
#ifndef CAMPAIGN_CORE_WINDOWS_FILE_ARCHIVES_H
#define CAMPAIGN_CORE_WINDOWS_FILE_ARCHIVES_H

#include "app_text.h"
#include "archive.h"
#include "containers.h"
#include "output_device.h"
#include "platform_windows.h"
#include "windows_files.h"

// Reads a file through a buffer of 1024 bytes. 0x454 bytes.
class FWindowsFileReader : public FArchive {
public:
    HANDLE Handle;
    FOutputDevice *Error;
    INT Size;
    INT Pos;
    INT BufferBase;
    INT BufferCount;
    BYTE Buffer[1024];

    // FWindowsFileReader::FWindowsFileReader (0x99d0): reads the first bytes of an open file at once.
    FWindowsFileReader(HANDLE InHandle, FOutputDevice *InError, INT InSize)
        : Handle(InHandle), Error(InError), Size(InSize), Pos(0), BufferBase(0), BufferCount(0)
    {
        ArIsLoading = ArIsPersistent = 1;
    }
    virtual ~FWindowsFileReader()
    {
        if (Handle)
            Close();
    }

    // FWindowsFileReader::Precache (0xac30): fills the buffer up to the next multiple of 1024 bytes.
    virtual void Precache(INT HintCount)
    {
        BufferBase = Pos;
        BufferCount = Min(Min(HintCount, (INT)(sizeof(Buffer) - (Pos & (sizeof(Buffer) - 1)))), Size - Pos);
        DWORD Count = 0;
        ReadFile(Handle, Buffer, BufferCount, &Count, 0);
        if (Count != (DWORD)BufferCount) {
            ArIsError = 1;
            Error->Logf(L"ReadFile failed: Count=%i BufferCount=%i Error=%s", Count, BufferCount,
                        appGetSystemErrorMessage());
        }
    }

    // FWindowsFileReader::Seek (0x9c20): goes to a place of the file and forgets the buffer.
    virtual void Seek(INT InPos)
    {
        if (SetFilePointer(Handle, InPos, 0, FILE_BEGIN) == (DWORD)-1) {
            ArIsError = 1;
            Error->Logf(L"SetFilePointer Failed %i/%i: %i %s", InPos, Size, Pos, appGetSystemErrorMessage());
        }
        Pos = InPos;
        BufferBase = InPos;
        BufferCount = 0;
    }
    virtual INT Tell() { return Pos; }
    virtual INT TotalSize() { return Size; }
    virtual UBOOL Close()
    {
        if (Handle)
            CloseHandle(Handle);
        Handle = 0;
        return !ArIsError;
    }

    // FWindowsFileReader::Serialize (0xacc0): copies out of the buffer, and reads large pieces directly.
    virtual void Serialize(void *V, INT Length)
    {
        while (Length > 0) {
            INT Copy = Min(Length, BufferBase + BufferCount - Pos);
            if (Copy == 0) {
                if (Length >= sizeof(Buffer)) {
                    DWORD Count = 0;
                    ReadFile(Handle, V, Length, &Count, 0);
                    if (Count != (DWORD)Length) {
                        ArIsError = 1;
                        Error->Logf(L"ReadFile failed: Count=%i Length=%i Error=%s", Count, Length,
                                    appGetSystemErrorMessage());
                    }
                    Pos += Length;
                    BufferBase += Length;
                    return;
                }
                Precache(0x7fffffff);
                Copy = Min(Length, BufferBase + BufferCount - Pos);
                if (Copy <= 0) {
                    ArIsError = 1;
                    Error->Logf(L"ReadFile beyond EOF %i+%i/%i", Pos, Length, Size);
                }
                if (ArIsError)
                    return;
            }
            appMemcpy(V, Buffer + Pos - BufferBase, Copy);
            Pos += Copy;
            Length -= Copy;
            V = (BYTE *)V + Copy;
        }
    }
};

// Writes a file through a buffer of 4096 bytes. 0x104c bytes.
class FWindowsFileWriter : public FArchive {
public:
    HANDLE Handle;
    FOutputDevice *Error;
    INT Pos;
    INT BufferCount;
    BYTE Buffer[4096];

    // FWindowsFileWriter::FWindowsFileWriter (0x9f40): writes an open file from the place given.
    FWindowsFileWriter(HANDLE InHandle, FOutputDevice *InError, INT InPos)
        : Handle(InHandle), Error(InError), Pos(InPos), BufferCount(0)
    {
        ArIsSaving = ArIsPersistent = 1;
    }
    // FWindowsFileWriter::~FWindowsFileWriter (0xae90): closes the file if nobody has done it.
    virtual ~FWindowsFileWriter()
    {
        if (Handle)
            Close();
        Handle = 0;
    }

    // FWindowsFileWriter::Seek (0x9f80): writes what is waiting and goes to a place of the file.
    virtual void Seek(INT InPos)
    {
        Flush();
        if (SetFilePointer(Handle, InPos, 0, FILE_BEGIN) == (DWORD)-1) {
            ArIsError = 1;
            Error->Logf(LocalizeError("SeekFailed", L"Core", 0));
        }
        Pos = InPos;
    }
    virtual INT Tell() { return Pos; }

    // FWindowsFileWriter::VirtualSlot16 (0x9fe0): makes the file as long as given and goes back to its start.
    virtual void VirtualSlot16(INT Size)
    {
        SetFilePointer(Handle, Size, 0, FILE_BEGIN);
        SetEndOfFile(Handle);
        SetFilePointer(Handle, 0, 0, FILE_BEGIN);
    }

    // FWindowsFileWriter::Close (0xa020): writes what is waiting and closes the file.
    virtual UBOOL Close()
    {
        Flush();
        if (Handle && !CloseHandle(Handle)) {
            ArIsError = 1;
            Error->Logf(LocalizeError("WriteFailed", L"Core", 0));
        }
        Handle = 0;
        return !ArIsError;
    }

    // FWindowsFileWriter::Serialize (0xa080): collects bytes and writes the buffer each time that it is full.
    virtual void Serialize(void *V, INT Length)
    {
        Pos += Length;
        INT Copy;
        while (Length > (Copy = sizeof(Buffer) - BufferCount)) {
            appMemcpy(Buffer + BufferCount, V, Copy);
            BufferCount += Copy;
            Length -= Copy;
            V = (BYTE *)V + Copy;
            Flush();
        }
        if (Length) {
            appMemcpy(Buffer + BufferCount, V, Length);
            BufferCount += Length;
        }
    }

    // FWindowsFileWriter::Flush (0xa110): writes what is waiting in the buffer.
    virtual void Flush()
    {
        if (BufferCount) {
            DWORD Result = 0;
            if (!WriteFile(Handle, Buffer, BufferCount, &Result, 0)) {
                ArIsError = 1;
                Error->Logf(LocalizeError("WriteFailed", L"Core", 0));
            }
        }
        BufferCount = 0;
    }
};

#endif // CAMPAIGN_CORE_WINDOWS_FILE_ARCHIVES_H
