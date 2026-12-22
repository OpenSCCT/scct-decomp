// versus_wide_string.h -- the reference-counted wide string the address parser uses
//
// Every string points past a header that names its manager, its length, its room and its owner
// count. This is the compiler vendor's library string rather than the engine's FString; only what
// one object of the retail program uses is declared. Names are ours.

#ifndef VERSUS_WIDE_STRING_H
#define VERSUS_WIDE_STRING_H

typedef int INT;
typedef int UBOOL;
typedef unsigned int UINT;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef char ANSICHAR;
typedef void *HINSTANCE;
typedef void *HRSRC;
typedef void *HGLOBAL;

typedef unsigned int size_t;

extern "C" {
void *__cdecl memcpy(void *Dest, const void *Src, size_t Count);
long __cdecl _InterlockedIncrement(long *Value);
long __cdecl _InterlockedDecrement(long *Value);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *String, TCHAR Char);
__declspec(dllimport) int __cdecl wcscmp(const TCHAR *A, const TCHAR *B);
__declspec(dllimport) TCHAR *__cdecl _wcslwr(TCHAR *String);
__declspec(dllimport) HGLOBAL __stdcall LoadResource(HINSTANCE Module, HRSRC Resource);
__declspec(dllimport) void *__stdcall LockResource(HGLOBAL Resource);
__declspec(dllimport) UINT __stdcall SizeofResource(HINSTANCE Module, HRSRC Resource);
__declspec(dllimport) HRSRC __stdcall FindResourceW(
    HINSTANCE Module, const TCHAR *Name, const TCHAR *Type);
__declspec(dllimport) HRSRC __stdcall FindResourceExW(
    HINSTANCE Module, const TCHAR *Type, const TCHAR *Name, _WORD Language);
__declspec(dllimport) int __stdcall MultiByteToWideChar(UINT CodePage, UINT Flags,
    const ANSICHAR *Source, int SourceLength, TCHAR *Dest, int DestLength);
}
#pragma intrinsic(memcpy, _InterlockedIncrement, _InterlockedDecrement)

#define RESOURCE_ID(Id) ((const TCHAR *)(UINT)(_WORD)(Id))
#define STRING_TABLE RESOURCE_ID(6)

// Raises the library's own exception for a failed call.
__declspec(noreturn) void ThrowResult(long Result);

// The code page conversions use.
extern UINT(__stdcall *GGetCodePage)();

class FWideStringManager;

// What sits in front of the characters. A negative owner count means the text is locked.
struct FWideStringHeader {
    FWideStringManager *Manager;
    INT Length;
    INT Room;
    long Owners;

    TCHAR *GetText() { return (TCHAR *)(this + 1); }
    bool IsLocked() const { return Owners < 0; }
    bool IsShared() const { return Owners > 1; }
    void AddOwner() { _InterlockedIncrement(&Owners); }
    inline void Release();
};

class FWideStringManager {
public:
    virtual FWideStringHeader *Allocate(INT Length, INT CharSize) = 0;
    virtual void Free(FWideStringHeader *Header) = 0;
    virtual FWideStringHeader *Reallocate(FWideStringHeader *Header, INT Length, INT CharSize) = 0;
    virtual FWideStringHeader *GetEmpty() = 0;
    virtual FWideStringManager *Clone() = 0;
};

inline void FWideStringHeader::Release()
{
    if (_InterlockedDecrement(&Owners) <= 0)
        Manager->Free(this);
}

// The manager strings use when none is named.
class FDefaultStringManager : public FWideStringManager {
public:
    virtual FWideStringHeader *Allocate(INT Length, INT CharSize);
    virtual void Free(FWideStringHeader *Header);
    virtual FWideStringHeader *Reallocate(FWideStringHeader *Header, INT Length, INT CharSize);
    virtual FWideStringHeader *GetEmpty();
    virtual FWideStringManager *Clone();
};

extern FDefaultStringManager GStringManager;

inline FWideStringManager *GetDefaultManager() { return &GStringManager; }

// One string of a string table resource.
struct FResourceString {
    _WORD Length;
    TCHAR Text[1];
};

// The program's modules, searched in order for resources.
class FResourceModules {
public:
    HINSTANCE GetModule(INT Index);
};

extern FResourceModules GResourceModules;

const FResourceString *GetResourceString(HINSTANCE Module, HRSRC Resource, UINT Id);
HINSTANCE FindStringModule(UINT Id, _WORD Language);

// The text itself: who owns it and how it grows.
class FWideStringBase {
public:
    TCHAR *Text;

    FWideStringBase(FWideStringManager *Manager) { Attach(Manager->GetEmpty()); }
    FWideStringBase(const FWideStringBase &Other) { Attach(CloneHeader(Other.GetHeader())); }
    FWideStringBase(const TCHAR *Source, INT Length, FWideStringManager *Manager)
    {
        FWideStringHeader *Header = Manager->Allocate(Length, sizeof(TCHAR));
        if (!Header)
            ThrowNoMemory();
        Attach(Header);
        SetLength(Length);
        memcpy(Text, Source, Length * sizeof(TCHAR));
    }
    ~FWideStringBase() { GetHeader()->Release(); }

    INT GetLength() const { return GetHeader()->Length; }
    FWideStringManager *GetManager() const { return GetHeader()->Manager->Clone(); }
    TCHAR *GetBuffer(INT Length)
    {
        PrepareWrite(Length);
        return Text;
    }
    void SetLength(INT Length)
    {
        GetHeader()->Length = Length;
        Text[Length] = 0;
    }
    void Empty();

private:
    FWideStringHeader *GetHeader() const { return (FWideStringHeader *)Text - 1; }
    void Attach(FWideStringHeader *Header) { Text = Header->GetText(); }
    void PrepareWrite(INT Length)
    {
        FWideStringHeader *Header = GetHeader();
        INT Unshared = 1 - Header->Owners;
        INT Spare = Header->Room - Length;
        if ((Unshared | Spare) < 0)
            GrowForWrite(Length);
    }
    void GrowForWrite(INT Length);
    void Fork(INT Length);
    void Reallocate(INT Length);
    static FWideStringHeader *CloneHeader(FWideStringHeader *Header);
    __declspec(noreturn) static void ThrowNoMemory();
};

class FWideString : public FWideStringBase {
public:
    FWideString(const FWideString &Other) : FWideStringBase(Other) {}
    FWideString(const ANSICHAR *Source);
    FWideString(const ANSICHAR *Source, FWideStringManager *Manager);
    FWideString(const TCHAR *Source, INT Length, FWideStringManager *Manager)
        : FWideStringBase(Source, Length, Manager)
    {
    }
    ~FWideString() {}

    FWideString &operator=(const ANSICHAR *Source);

    INT Find(TCHAR Char, INT Start = 0) const
    {
        INT Length = GetLength();
        if (Start < 0 || Start >= Length)
            return -1;
        const TCHAR *Found = wcschr(Text + Start, Char);
        if (!Found)
            return -1;
        return Found - Text;
    }
    FWideString Mid(INT First, INT Count) const;
    FWideString &MakeLower()
    {
        INT Length = GetLength();
        _wcslwr(GetBuffer(Length));
        SetLength(Length);
        return *this;
    }
    UBOOL LoadString(HINSTANCE Module, UINT Id);

private:
    bool LoadIfId(const void *Source);
};

bool operator!=(const FWideString &A, const ANSICHAR *B);

#endif
