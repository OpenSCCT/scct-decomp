// config_file_read.cpp -- reading the text of a configuration file into its sections

#include "config_file_read.h"
#include "array_destroy_plain.h"
#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "containers.h"
#include "array_free.h"
#include "app_stricmp.h"
#include "string_compare.h"

// FConfigFile::ProcessInputFileContents: reads the sections and values of a text that is in memory.
void FConfigFile::ProcessInputFileContents(FString &Contents)
{
    Empty();
    TCHAR *Ptr = (TCHAR *)*Contents;
    FConfigSection *CurrentSection = 0;
    UBOOL Done = 0;
    while (!Done) {
        while (*Ptr == '\r' || *Ptr == '\n')
            Ptr++;
        TCHAR *Start = Ptr;
        while (*Ptr && *Ptr != '\r' && *Ptr != '\n')
            Ptr++;
        if (*Ptr == 0)
            Done = 1;
        *Ptr++ = 0;
        if (*Start == '[' && Start[appStrlen(Start) - 1] == ']') {
            Start++;
            Start[appStrlen(Start) - 1] = 0;
            ExtractNumberMarker_11960(Start);
            ExtractNumberMarker_11960(Start);
            if (CurrentSection)
                CurrentSection->Shrink();
            CurrentSection = Find(Start);
            if (!CurrentSection)
                CurrentSection = &Set(Start, FConfigSection());
        } else if (CurrentSection && *Start) {
            TCHAR *Value = appStrstr(Start, L"=");
            if (Value) {
                *Value++ = 0;
                ExtractNumberMarker_11960(Start);
                ExtractNumberMarker_11960(Start);
                if (*Value == '\"' && Value[appStrlen(Value) - 1] == '\"') {
                    Value++;
                    Value[appStrlen(Value) - 1] = 0;
                }
                CurrentSection->Add(Start, Value);
            }
        }
    }
    CurrentSection->Shrink();
    Shrink();
}

// FConfigFile::Read: loads a file from disk and reads its sections and values.
void FConfigFile::Read(const TCHAR *Filename)
{
    Empty();
    FString Text;
    if (appLoadFileToString(Text, Filename, GFileManager)) {
        TCHAR *Ptr = (TCHAR *)*Text;
        FConfigSection *CurrentSection = 0;
        UBOOL Done = 0;
        while (!Done) {
            while (*Ptr == '\r' || *Ptr == '\n')
                Ptr++;
            TCHAR *Start = Ptr;
            while (*Ptr && *Ptr != '\r' && *Ptr != '\n')
                Ptr++;
            if (*Ptr == 0)
                Done = 1;
            *Ptr++ = 0;
            if (*Start == '[' && Start[appStrlen(Start) - 1] == ']') {
                Start++;
                Start[appStrlen(Start) - 1] = 0;
                ExtractNumberMarker_11960(Start);
                ExtractNumberMarker_11960(Start);
                CurrentSection = Find(Start);
                if (!CurrentSection)
                    CurrentSection = &Set(Start, FConfigSection());
            } else if (CurrentSection && *Start) {
                TCHAR *Value = appStrstr(Start, L"=");
                if (Value) {
                    *Value++ = 0;
                    ExtractNumberMarker_11960(Start);
                    ExtractNumberMarker_11960(Start);
                    if (*Value == '\"' && Value[appStrlen(Value) - 1] == '\"') {
                        Value++;
                        Value[appStrlen(Value) - 1] = 0;
                    }
                    CurrentSection->Add(Start, Value);
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *Address);
void Driver_ConfigFileRead(FConfigFile *File, FString *Contents, const TCHAR *Filename)
{
    Escape(&GFileManager);
    Escape(&GMalloc);
    File->ProcessInputFileContents(*Contents);
    File[1].Read(Filename);
}

// The body follows the unit versus-vd-147e0. Never a unit of its own; noinline stands for the
// callers this link does not have.

// The link reads the functions below as context. Other sources record them.

// template TArray::~TArray
template<> __declspec(noinline) TArray<BYTE>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(BYTE));
}

// The bodies of units recorded elsewhere, at the offsets given, under the names that
// core/config_file_read.h gives them. Never a unit of its own.

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);

inline void *operator new[](unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
inline void *operator new(unsigned int, void *Storage) { return Storage; }
DWORD appStrihash(const TCHAR *Text);

// template  void TArray::Empty
template <class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

template <class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template <class T> inline void TArray<T>::Shrink()
{
    if (ArrayMax != ArrayNum) {
        ArrayMax = ArrayNum;
        Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
    }
}

// template  TMapBase::~TMapBase
template <class TK, class TI> __declspec(noinline) TMapBase<TK, TI>::~TMapBase()
{
    if (Hash)
        GMalloc->Free(Hash);
    Hash = 0;
    HashCount = 0;
}

// template  void TMapBase::Rehash
template <class TK, class TI> __declspec(noinline) void TMapBase<TK, TI>::Rehash()
{
    INT *NewHash = new (L"HashMapHash") INT[HashCount];
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = Pairs(i);
        INT iHash = appStrihash(*Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// template  void TMapBase::Shrink
template <class TK, class TI> __declspec(noinline) void TMapBase<TK, TI>::Shrink()
{
    Pairs.Shrink();
    while (HashCount > Pairs.Num() * 2 + 8)
        HashCount /= 2;
    Rehash();
}

// template  TI *TMapBase::Find
template <class TK, class TI> __declspec(noinline) TI *TMapBase<TK, TI>::Find(const TK &Key)
{
    for (INT i = Hash[appStrihash(*Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
        if (Pairs(i).Key == Key)
            return &Pairs(i).Value;
    return 0;
}

// FConfigSection::Add
__declspec(noinline) FString &FConfigSection::Add(const TCHAR *InKey, const TCHAR *InValue)
{
    TPair &Pair = *new (&Pairs(Pairs.FArray::Add(1, sizeof(TPair)))) TPair(InKey, InValue);
    INT iHash = appStrihash(*Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[iHash];
    Hash[iHash] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num()) {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

template void TArray<TMapBase<FString, FConfigSection>::TPair>::Empty(INT Slack);
template TArray<TMapBase<FString, FString>::TPair>::~TArray();
template TMapBase<FString, FString>::~TMapBase();
template void TMapBase<FString, FString>::Rehash();
template void TMapBase<FString, FConfigSection>::Rehash();
template void TMapBase<FString, FString>::Shrink();
template void TMapBase<FString, FConfigSection>::Shrink();
template FConfigSection *TMapBase<FString, FConfigSection>::Find(const FString &Key);
