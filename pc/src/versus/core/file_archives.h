// file_archives.h -- the archives that read and write files
//
// The names of the compressed ones are neutral.
#ifndef VERSUS_CORE_FILE_ARCHIVES_H
#define VERSUS_CORE_FILE_ARCHIVES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "archive.h"
#include "output_device.h"

typedef void *HANDLE;

enum { FILE_BUFFER_SIZE = 4096 };

const TCHAR *appGetSystemErrorMessage(INT Error = 0);
void __cdecl appMemcpy(void *Dest, const void *Source, INT Count);

class FArchiveFileReader : public FArchive {
public:
    FArchiveFileReader(HANDLE InHandle, FOutputDevice *InError, INT InSize);
    ~FArchiveFileReader();
    void Seek(INT InPos);
    void Precache(INT HintCount);
    UBOOL Close();
    void Serialize(void *Data, INT Num);

    HANDLE Handle;              // 0x40
    FOutputDevice *Error;       // 0x44
    INT Size;                   // 0x48
    INT Pos;                    // 0x4c
    INT BufferBase;             // 0x50
    INT BufferCount;            // 0x54
    BYTE *Buffer;               // 0x58
};

class FArchiveFileWriter : public FArchive {
public:
    FArchiveFileWriter(HANDLE InHandle, FOutputDevice *InError, INT InPos);
    ~FArchiveFileWriter();
    void Seek(INT InPos);
    UBOOL Close();
    void Serialize(void *Data, INT Num);
    void Flush();

    HANDLE Handle;              // 0x40
    FOutputDevice *Error;       // 0x44
    INT Pos;                    // 0x48
    INT BufferCount;            // 0x4c
    BYTE Buffer[FILE_BUFFER_SIZE];  // 0x50
};

// Reads the whole of another archive at once and unpacks it.
class FArchiveCompressedReader : public FArchive {
public:
    FArchiveCompressedReader(FArchive *InInner);
    ~FArchiveCompressedReader();
    void Seek(INT Position);
    void Serialize(void *Data, INT Num);
    void CloseInner()
    {
        if (Inner) {
            Inner->Close();
            delete Inner;
            Inner = 0;
        }
    }
    UBOOL Close();

    FArchive *Inner;            // 0x40
    INT Pos;                    // 0x44
    INT BufferBase;             // 0x48
    INT Size;                   // 0x4c
    INT Total;                  // 0x50
    BYTE *Buffer;               // 0x54
    BYTE *CompressedBuffer;     // 0x58
};

// Collects 15 megabytes at a time and writes them packed to another archive.
class FArchiveCompressedWriter : public FArchive {
public:
    FArchiveCompressedWriter(FArchive *InInner);
    ~FArchiveCompressedWriter();
    void Seek(INT Position);
    void Serialize(void *Data, INT Num);
    void Flush();
    UBOOL Close()
    {
        if (Inner) {
            Flush();
            ArIsError = Inner->Close() == 0;
            delete Inner;
            Inner = 0;
        }
        return !ArIsError;
    }

    FArchive *Inner;            // 0x40
    INT TotalWritten;           // 0x44
    INT Count;                  // 0x48
    INT Extra;                  // 0x4c
    BYTE Buffer[0xf00000];      // 0x50
    INT BlockHeader[2];         // 0xf00050
    BYTE Compressed[0xf00ff8];  // 0xf00058
    INT TotalUncompressed;      // 0x1e01050
    INT TotalCompressed;        // 0x1e01054
};

#endif
