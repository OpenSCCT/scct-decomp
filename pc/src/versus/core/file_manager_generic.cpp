// file_manager_generic.cpp -- FFileManagerGeneric: copying a file, making and deleting directories
//
// Copy (UE2 FFileManagerGeneric.h) also packs a file to .uz2 with zlib and unpacks it.

#include "../build.h"
#include "../../unreal_types.h"
#include "archive.h"
#include "output_device.h"
#include "windows_file_manager.h"
#include "containers.h"
#include "base.h"
#include "memory_allocator.h"
#include "array_free.h"
#include "array_assign.h"

typedef unsigned long uLong;

extern "C" int __cdecl compress(BYTE *dest, uLong *destLen, const BYTE *source, uLong sourceLen);
extern "C" int __cdecl uncompress(BYTE *dest, uLong *destLen, const BYTE *source, uLong sourceLen);

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }

class FCopyProgress
{
public:
    virtual UBOOL Poll(FLOAT Fraction) = 0;
};

enum { FILEWRITE_NoReplaceExisting = 2, FILEWRITE_EvenIfReadOnly = 4 };
enum { FILECOPY_Normal = 0, FILECOPY_Compress = 1, FILECOPY_Decompress = 2 };
enum
{
    COPY_OK = 0,
    COPY_MiscFail = 1,
    COPY_ReadFail = 2,
    COPY_WriteFail = 3,
    COPY_CompFail = 4,
    COPY_DecompFail = 5,
    COPY_Canceled = 6,
};

// FFileManagerGeneric::Copy
DWORD FFileManagerGeneric::Copy(const TCHAR *InDestFile, const TCHAR *InSrcFile, UBOOL ReplaceExisting, UBOOL EvenIfReadOnly, UBOOL Attributes, DWORD Compress, FCopyProgress *Progress)
{
    if (Progress && !Progress->Poll(0.0f))
        return COPY_Canceled;
    DWORD Result = COPY_OK;
    FString SrcFile = InSrcFile;
    FString DestFile = InDestFile;
    switch (Compress)
    {
    case FILECOPY_Compress:
        DestFile = DestFile + L".uz2";
        break;
    case FILECOPY_Decompress:
        SrcFile = SrcFile + L".uz2";
        break;
    }
    FArchive *Src = CreateFileReader(*SrcFile, 0, GNull, 0);
    if (!Src)
        Result = COPY_ReadFail;
    else
    {
        INT Size = Src->TotalSize();
        FArchive *Dest = CreateFileWriter(*DestFile, (ReplaceExisting ? 0 : FILEWRITE_NoReplaceExisting) | (EvenIfReadOnly ? FILEWRITE_EvenIfReadOnly : 0), GNull, 0);
        if (!Dest)
            Result = COPY_WriteFail;
        else
        {
            INT Percent = 0, NewPercent = 0;
            BYTE Buffer[0x8000];
            BYTE CompBuffer[0x8148];
            switch (Compress)
            {
            case FILECOPY_Normal:
                for (INT Total = 0; Total < Size; Total += sizeof(Buffer))
                {
                    INT Count = Min(Size - Total, (INT)sizeof(Buffer));
                    Src->Serialize(Buffer, Count);
                    if (Src->IsError())
                    {
                        Result = COPY_ReadFail;
                        break;
                    }
                    Dest->Serialize(Buffer, Count);
                    if (Dest->IsError())
                    {
                        Result = COPY_WriteFail;
                        break;
                    }
                    NewPercent = Total * 100 / Size;
                    if (Progress && Percent != NewPercent && !Progress->Poll(NewPercent * 0.01f))
                    {
                        Result = COPY_Canceled;
                        break;
                    }
                    Percent = NewPercent;
                }
                break;
            case FILECOPY_Compress:
                for (INT Total = 0; Total < Size; Total += sizeof(Buffer))
                {
                    INT Count = Min(Size - Total, (INT)sizeof(Buffer));
                    Src->Serialize(Buffer, Count);
                    if (Src->IsError())
                    {
                        Result = COPY_ReadFail;
                        break;
                    }
                    uLong CompSize = sizeof(CompBuffer);
                    if (compress(CompBuffer, &CompSize, Buffer, Count) != 0)
                    {
                        Result = COPY_CompFail;
                        break;
                    }
                    Dest->Serialize(&CompSize, sizeof(CompSize));
                    Dest->Serialize(&Count, sizeof(Count));
                    Dest->Serialize(CompBuffer, CompSize);
                    if (Dest->IsError())
                    {
                        Result = COPY_WriteFail;
                        break;
                    }
                    NewPercent = Total * 100 / Size;
                    if (Progress && Percent != NewPercent && !Progress->Poll(NewPercent * 0.01f))
                    {
                        Result = COPY_Canceled;
                        break;
                    }
                    Percent = NewPercent;
                }
                break;
            case FILECOPY_Decompress:
                while (!Src->AtEnd())
                {
                    uLong CompSize, UncompSize;
                    Src->Serialize(&CompSize, sizeof(CompSize));
                    Src->Serialize(&UncompSize, sizeof(UncompSize));
                    if (CompSize > sizeof(CompBuffer) || UncompSize > sizeof(Buffer))
                    {
                        Result = COPY_DecompFail;
                        break;
                    }
                    Src->Serialize(CompBuffer, CompSize);
                    if (Src->IsError())
                    {
                        Result = COPY_ReadFail;
                        break;
                    }
                    if (uncompress(Buffer, &UncompSize, CompBuffer, CompSize) != 0)
                    {
                        Result = COPY_DecompFail;
                        break;
                    }
                    Dest->Serialize(Buffer, UncompSize);
                    if (Dest->IsError())
                    {
                        Result = COPY_WriteFail;
                        break;
                    }
                    NewPercent = Src->Tell() * 100 / Size;
                    if (Progress && Percent != NewPercent && !Progress->Poll(NewPercent * 0.01f))
                    {
                        Result = COPY_Canceled;
                        break;
                    }
                    Percent = NewPercent;
                }
                break;
            }
            if (Result == COPY_OK)
                if (!Dest->Close())
                    Result = COPY_WriteFail;
            delete Dest;
            if (Result != COPY_OK)
                Delete(*DestFile, 0, 0);
        }
        if (Result == COPY_OK)
            if (!Src->Close())
                Result = COPY_ReadFail;
        delete Src;
    }
    if (Progress && Result == COPY_OK && !Progress->Poll(1.0f))
        Result = COPY_Canceled;
    return Result;
}

#define TEXT(s) L##s

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Character);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline const TCHAR *appStrchr(const TCHAR *Text, INT Character) { return wcschr(Text, Character); }
inline TCHAR appToUpper(TCHAR c) { return (c < 'a' || c > 'z') ? c : c + 'A' - 'a'; }
inline TCHAR appToLower(TCHAR c) { return (c < 'A' || c > 'Z') ? c : c + 'a' - 'A'; }

extern const TCHAR BackslashText[];         // "\\"
extern const TCHAR NetworkRootText[];       // "\\\\"

// FFileManagerGeneric::MakeDirectory: makes each directory of a path that does not exist.
UBOOL FFileManagerGeneric::MakeDirectory(const TCHAR *Path, UBOOL Tree)
{
    INT CreateCount = 0;
    INT SlashCount = 0;
    TCHAR Full[256] = TEXT("");
    TCHAR *Ptr = Full;
    for (;; *Ptr++ = *Path++) {
        if (*Path == '\\' || *Path == 0) {
            if (SlashCount++ > 0 && !IsDrive(Full)) {
                *Ptr = 0;
                if (!MakeDirectory(Full, 0))
                    return 0;
                CreateCount++;
            }
            if (*Path == 0)
                break;
        }
    }
    return CreateCount != 0;
}

// Whether a path names a drive, a network share or a root; recorded from
// core/file_archives_is_drive.cpp.
__declspec(noinline) UBOOL FFileManagerGeneric::IsDrive(const TCHAR *Path)
{
    if (appStricmp(Path, TEXT("")) == 0)
        return 1;
    else if (appToUpper(Path[0]) != appToLower(Path[0]) && Path[1] == ':' && Path[2] == 0)
        return 1;
    else if (appStricmp(Path, BackslashText) == 0)
        return 1;
    else if (appStricmp(Path, NetworkRootText) == 0)
        return 1;
    else if (Path[0] == '\\' && Path[1] == '\\' && !appStrchr(Path + 2, '\\'))
        return 1;
    else if (Path[0] == '\\' && Path[1] == '\\' && appStrchr(Path + 2, '\\') &&
             !appStrchr(appStrchr(Path + 2, '\\') + 1, '\\'))
        return 1;
    else
        return 0;
}

// Scaffolding for the link, not part of the units.
#include "file_manager_scaffold.h"
inline void *operator new(unsigned int, void *Memory) { return Memory; }
void Escape(void *);

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }

// guess: assertions that this build compiles out. They emit nothing, but the link still sees a
// branch that never returns, and that decides which calls after it are expanded: retail expands
// the list's destructor at two of its four sites. What each one tests is not known.
__declspec(noreturn) void FailAssert(const char *Expression);
#define check(Expression) { if (0) FailAssert(#Expression); }

inline FString &FString::operator*=(const TCHAR *Str)
{
    if (ArrayNum > 1 && (*this)(ArrayNum - 2) != '\\')
        *this += TEXT("\\");
    return *this += Str;
}

template<class T> inline TArray<T>::~TArray()
{
    check(ArrayNum >= 0);
    Remove(0, ArrayNum);
}

template<class T> inline void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template<class T> void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

template<class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

// The path join operators, recorded from core/string_path_join.cpp.
FString FString::operator*(const TCHAR *Text) const
{
    return FString(*this) *= Text;
}

FString FString::operator*(const FString &Text) const
{
    return operator*(*Text);
}

// FFileManagerGeneric::DeleteDirectory: deletes a directory's files and directories, then itself.
UBOOL FFileManagerGeneric::DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree)
{
    if (!appStrlen(Path))
        return 0;
    FString Spec = FString(Path) * TEXT("*");
    TArray<FString> List = FindFiles(*Spec, 1, 0);
    for (INT i = 0; i < List.Num(); i++)
        if (!Delete(*(FString(Path) * List(i)), 1, 1))
            return 0;
    List = FindFiles(*Spec, 0, 1);
    for (i = 0; i < List.Num(); i++)
        if (!DeleteDirectory(*(FString(Path) * List(i)), 1, 1))
            return 0;
    return DeleteDirectory(Path, RequireExists, 0);
}

void MayThrow(void *);
TArray<FString> MakeList();

FFileManagerGeneric *Driver_9160(void *Memory)
{
    FFileManagerGeneric *Manager = new (Memory) FScaffoldFileManager;
    Escape(Manager);
    return Manager;
}

FFileManagerGeneric *Driver_9210(void *Memory, TArray<FString> &Dest, FString *Out,
                                 const FString &A, const FString &B)
{
    Escape(&GMalloc);
    FFileManagerGeneric *Manager = new (Memory) FScaffoldFileManager;
    Escape(Manager);
    Dest = MakeList();
    TArray<FString> Lists[2];
    MayThrow(Lists);
    Out[0] += *(A * B);
    Out[1] += *(B * A);
    return Manager;
}
