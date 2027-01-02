// directory_tree_views.h -- the strings, the lists and the file manager for the deletion of a folder tree
//
// Retail calls the destructors of the two arrays here, while the compiler expands them in a file that sees their
// bodies. So the classes stand here once more with declarations in the places of those bodies.
#ifndef CAMPAIGN_CORE_DIRECTORY_TREE_VIEWS_H
#define CAMPAIGN_CORE_DIRECTORY_TREE_VIEWS_H

#include "../../unreal_types.h"
#include "app_memory.h"
#include "app_text.h"
#include "memory_allocator.h"

class FArchive;
class FOutputDevice;

// VIEW: part of TArray, to be joined with containers.h
template<class T> class TArray {
public:
    T *Data;                    // 0x00
    INT ArrayNum;               // 0x04
    INT ArrayMax;               // 0x08

    TArray(INT InNum) : Data(0), ArrayNum(InNum), ArrayMax(InNum) { Resize(); }
    TArray(const TArray &Other);
    ~TArray();
    TArray &operator=(const TArray &Other);
    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
    void Resize() { Data = (T *)GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray::_WORD"); }
    void Empty()
    {
        ArrayNum = 0;
        ArrayMax = 0;
        Resize();
    }
};

// VIEW: part of FString, to be joined with containers.h
class FString : public TArray<TCHAR> {
public:
    FString(const TCHAR *In) : TArray<TCHAR>(*In ? (appStrlen(In) + 1) : 0)
    {
        if (ArrayNum)
            appMemcpy(Data, In, ArrayNum * sizeof(TCHAR));
    }
    ~FString() { Empty(); }                         // 0xba70
    const TCHAR *operator*() const { return ArrayNum ? Data : L""; }
    FString operator*(const TCHAR *Str) const;      // 0x1c110
    FString operator*(const FString &Str) const;    // 0x1c1d0
};

// FAKEMATCH: FString itself, whose constructor (0xba00), destructor and path operator stay calls in the first loop,
// while the same functions are expanded in the second one. The name is invented.
class FPathText : public FString {
public:
    FPathText(const TCHAR *In);
    ~FPathText();
    const TCHAR *operator*() const { return FString::operator*(); }
    FPathText operator*(const FString &Str) const;
};

// VIEW: part of FFileManagerGeneric, to be joined with file_manager_views.h
class FFileManagerGeneric {
public:
    virtual void Init(UBOOL Startup);
    virtual void Shutdown();
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error);
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error);
    virtual INT FileSize(const TCHAR *Filename);
    virtual UBOOL Delete(const TCHAR *Filename, UBOOL RequireExists, UBOOL EvenReadOnly);
    virtual UBOOL Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes,
                       void (*Progress)(FLOAT Fraction), INT Unused);
    virtual UBOOL Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly, UBOOL Attributes);
    virtual unsigned __int64 GetFileTime(const TCHAR *Filename);
    virtual INT VirtualSlot9(INT);
    virtual INT FindNewestFile(const TArray<FString> &Files, UBOOL Written);
    virtual UBOOL MakeDirectory(const TCHAR *Path, UBOOL Tree);
    virtual UBOOL DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree);
    virtual TArray<FString> FindFiles(const TCHAR *Filename, UBOOL Files, UBOOL Directories);
};

#endif // CAMPAIGN_CORE_DIRECTORY_TREE_VIEWS_H
