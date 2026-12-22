// versus_sound_package_files.h -- the files that hold the streamed sounds of each package
//
// One object (0x10c97bf0) opens the .uas or .hds file, reads its table of packages and hands out
// 13 readers. No string or symbol names the classes: every name here is invented except the
// Vorbis library's own, which the import table gives.
#ifndef VERSUS_SOUND_PACKAGE_FILES_H
#define VERSUS_SOUND_PACKAGE_FILES_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"

typedef void *HANDLE;
typedef int BOOL;
typedef long LONG;
typedef unsigned int UINT;
#define INVALID_HANDLE_VALUE ((HANDLE)-1)
enum { FILE_BEGIN = 0, OPEN_EXISTING = 3, FILE_SHARE_READ = 1, FILE_ATTRIBUTE_NORMAL = 0x80 };
#define GENERIC_READ 0x80000000

// The critical section keeps the readers off the file while another one moves its position.
struct CRITICAL_SECTION {
    void *DebugInfo;
    LONG LockCount;
    LONG RecursionCount;
    HANDLE OwningThread;
    HANDLE LockSemaphore;
    DWORD SpinCount;
};

extern "C" {
__declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE Object);
__declspec(dllimport) DWORD __stdcall SetFilePointer(HANDLE File, LONG Distance, LONG *High,
    DWORD Method);
__declspec(dllimport) BOOL __stdcall ReadFile(HANDLE File, void *Buffer, DWORD Count,
    DWORD *BytesRead, void *Overlapped);
__declspec(dllimport) HANDLE __stdcall CreateFileW(const TCHAR *Name, DWORD Access, DWORD Share,
    void *Security, DWORD Creation, DWORD Flags, HANDLE Template);
__declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) INT __stdcall WideCharToMultiByte(UINT CodePage, DWORD Flags,
    const TCHAR *Source, INT SourceCount, ANSICHAR *Dest, INT Count, const ANSICHAR *Default,
    BOOL *bUsedDefault);
__declspec(dllimport) INT __stdcall MultiByteToWideChar(UINT CodePage, DWORD Flags,
    const ANSICHAR *Source, INT SourceCount, TCHAR *Dest, INT Count);
__declspec(dllimport) HANDLE __stdcall CreateFileA(const ANSICHAR *Name, DWORD Access, DWORD Share,
    void *Security, DWORD Creation, DWORD Flags, HANDLE Template);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Source);
__declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
int __cdecl strcmp(const char *A, const char *B);
char *__cdecl strcpy(char *Dest, const char *Source);
void *__cdecl _alloca(unsigned int Size);
void *__cdecl memset(void *Dest, int Value, unsigned int Count);
}
#pragma intrinsic(strcmp, strcpy, memset)
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Source) { return wcscpy(Dest, Source); }

// Text conversions on the stack. The program runs on a Unicode system only, so the ANSI call of
// a pair is never made.
#define GUnicodeOS 1
#define appAlloca(size) ((size == 0) ? 0 : _alloca((size + 7) & ~7))
inline INT winGetSizeANSI(const TCHAR *Source)
{
    return WideCharToMultiByte(0, 0, Source, -1, 0, 0, 0, 0);
}
inline ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Source, INT Count)
{
    WideCharToMultiByte(0, 0, Source, -1, Dest, Count, 0, 0);
    return Dest;
}
inline INT winGetSizeUNICODE(const ANSICHAR *Source)
{
    return MultiByteToWideChar(0, 0, Source, -1, 0, 0) * sizeof(TCHAR);
}
inline TCHAR *winToUNICODE(TCHAR *Dest, const ANSICHAR *Source, INT Count)
{
    MultiByteToWideChar(0, 0, Source, -1, Dest, Count);
    return Dest;
}
#define TCHAR_TO_ANSI(str) \
    winToANSI((ANSICHAR *)appAlloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define ANSI_TO_TCHAR(str) \
    winToUNICODE((TCHAR *)appAlloca(winGetSizeUNICODE(str)), str, \
        MultiByteToWideChar(0, 0, str, -1, 0, 0))
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))

// The Vorbis library. The size of a decoder comes from its allocation.
struct OggVorbis_File {
    BYTE unk_0[0x2d0];
};
struct vorbis_info {
    INT version;
    INT channels;
    LONG rate;
};
struct ov_callbacks {
    unsigned int (__cdecl *read_func)(void *Ptr, unsigned int Size, unsigned int Count,
        void *Source);
    int (__cdecl *seek_func)(void *Source, __int64 Offset, int Whence);
    int (__cdecl *close_func)(void *Source);
    long (__cdecl *tell_func)(void *Source);
};
extern "C" {
int ov_clear(OggVorbis_File *File);
int ov_open_callbacks(void *Source, OggVorbis_File *File, char *Initial, long Bytes,
    ov_callbacks Callbacks);
int ov_raw_seek(OggVorbis_File *File, long Position);
long ov_read(OggVorbis_File *File, char *Buffer, int Length, int bBigEndian, int WordBytes,
    int bSigned, int *Bitstream);
vorbis_info *ov_info(OggVorbis_File *File, int Link);
float ov_time_total(OggVorbis_File *File, int Link);
}

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};
inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void *operator new(unsigned int Size, FArray *Array)
{
    INT Index = Array->Add(1, Size);
    return (BYTE *)Array->Data + Index * Size;
}

class FString : public TArray<TCHAR> {
public:
    FString() {}
    FString(const TCHAR *In);
    FString(const FString &Other);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator+=(const TCHAR *Text);
    // Appends like operator+=, but the program has no copy of these outside their callers.
    void Append(const TCHAR *Text)
    {
        if (*Text) {
            if (ArrayNum) {
                INT Index = ArrayNum - 1;
                Add(appStrlen(Text));
                appStrcpy(&(*this)(Index), Text);
            } else {
                Add(appStrlen(Text) + 1);
                appStrcpy(&(*this)(0), Text);
            }
        }
    }
    void Append(const FString &Other)
    {
        if (Other.ArrayNum)
            Append(&Other(0));
    }
    FString operator+(const TCHAR *Text) const;
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

struct FNameEntry {
    INT Index;
    DWORD Flags;
    FNameEntry *HashNext;
    TCHAR Name[64];
};
class FName {
public:
    INT Index;

    const TCHAR *operator*() const { return Names(Index)->Name; }
    static TArray<FNameEntry *> Names;
};

// The object classes, as far as these functions use them.
class UClass;
class UObject {
public:
    BYTE unk_0[0x20];
    FName Name;
    UClass *Class;

    const TCHAR *GetName() const { return *Name; }
    static UObject *StaticFindObject(UClass *Class, UObject *InOuter, const TCHAR *Name,
        UBOOL ExactClass);
};
class USound : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};
#define ANY_PACKAGE ((UObject *)-1)
class UClass : public UObject {
};

// Where one sound lies in the file, and whether it is Vorbis data.
struct FPackagedSound {
    USound *Sound;
    DWORD Start;
    DWORD DataStart;
    DWORD DataEnd;
    INT Format;
};
enum { SOUNDFORMAT_Vorbis = 1 };

// One package of the file: its name, where its table is and whether the table was read.
struct FSoundPackage {
    ANSICHAR Name[0x40];
    DWORD Offset;
    UBOOL bLoaded;
    UBOOL bHeaderFile;
};

// The part of the file one Vorbis decoder reads.
struct FVorbisSource {
    HANDLE File;
    DWORD Start;
    DWORD End;
    DWORD Position;
};

struct FSoundReader {
    UBOOL bFree;
    DWORD Position;
    INT SoundIndex;
    OggVorbis_File *Decoder;
    FVorbisSource *Source;
};

// A reader is known by its number from 1, a sound's own .wav file by its handle plus 14.
enum { NUM_READERS = 13, FIRST_FILE_ID = NUM_READERS + 1 };

class FSoundPackageFiles {
public:
    FString Path;
    HANDLE SoundFile;
    HANDLE HeaderFile;
    TArray<FString> Folders;
    TArray<FPackagedSound> Sounds;
    TArray<FSoundPackage> Packages;
    FSoundReader Readers[NUM_READERS];
    CRITICAL_SECTION Section;

    UBOOL ReadPackages();
    UBOOL OpenFile(HANDLE *File, UBOOL bHeader);
    UBOOL SetPath(FString InPath);
    void AddFolder(FString Folder);
    UBOOL LoadPackage(const FString &Name);
    INT Open(USound *Sound);
    DWORD Seek(INT Id, DWORD Offset);
    DWORD ReadHeader(INT Id, TArray<BYTE> &Data);
    void GetInfo(INT Id, _WORD *Channels, DWORD *Rate, FLOAT *Duration);
    DWORD Read(INT Id, BYTE *Buffer, DWORD Count, BYTE Part, BYTE Parts);
    // The number of a free reader, from 0, or -1.
    INT FindFreeReader()
    {
        for (INT i = 0; i < NUM_READERS; i++) {
            if (Readers[i].bFree)
                return i;
        }
        return -1;
    }
    UBOOL IsVorbis(INT Id) { return Sounds(Readers[Id - 1].SoundIndex).Format == SOUNDFORMAT_Vorbis; }
    void Close(INT Id)
    {
        if (Id > NUM_READERS) {
            CloseHandle((HANDLE)(Id - FIRST_FILE_ID));
        } else {
            if (IsVorbis(Id)) {
                ov_clear(Readers[Id - 1].Decoder);
                GMalloc->Free(Readers[Id - 1].Decoder);
                GMalloc->Free(Readers[Id - 1].Source);
            }
            Readers[Id - 1].bFree = 1;
        }
    }
};
extern FSoundPackageFiles GSoundPackageFiles;

#endif // VERSUS_SOUND_PACKAGE_FILES_H
