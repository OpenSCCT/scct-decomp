// versus_wide_string.cpp -- the address parser and the string class it is built on
//
// The parser splits the web address of the game service's start page into host, port and path. The
// string functions are the ones the parser made the compiler emit beside it.

#include "versus_wide_string.h"

extern "C" size_t __cdecl strlen(const ANSICHAR *String);
#pragma intrinsic(strlen)
extern "C" __declspec(dllimport) int __cdecl atoi(const ANSICHAR *String);
extern "C" __declspec(dllimport) ANSICHAR *__cdecl strncpy(
    ANSICHAR *Dest, const ANSICHAR *Source, size_t Count);
ANSICHAR *appToAnsi(const TCHAR *Source, ANSICHAR *Dest);

// Where a web address points.
struct FWebAddress {
    ANSICHAR Host[0x400];
    ANSICHAR Path[0x400];
    _WORD Port;
};

// The part of the ubi.com client that reports statistics.
class FUbiStats {
public:
    UBOOL ParseAddress(const ANSICHAR *Address, FWebAddress *Out);
};

// FUbiStats::ParseAddress
UBOOL FUbiStats::ParseAddress(const ANSICHAR *Address, FWebAddress *Out)
{
    INT Length = strlen(Address);
    if (Length == 0)
        return 0;
    FWideString Whole(Address);
    FWideString Lower(Whole.MakeLower());
    if (Lower.Mid(0, 7) != "http://")
        return 0;
    FWideString Rest(Whole.Mid(7, Length - 7));
    INT Colon = Rest.Find(':');
    INT Slash = Rest.Find('/');
    if (Colon < 0)
        Out->Port = 80;
    else
        Out->Port = atoi(appToAnsi(Rest.Mid(Colon + 1, Slash - Colon - 1).GetBuffer(0), 0));
    if (Slash < 0) {
        Out->Path[0] = '/';
        Out->Path[1] = 0;
        Slash = Rest.GetLength();
    } else
        strncpy(Out->Path, appToAnsi(Rest.Mid(Slash, Length - Slash).GetBuffer(0), 0), 0x3ff);
    INT HostLength = Colon < 0 ? Slash : Colon;
    if (HostLength > 0) {
        strncpy(Out->Host, appToAnsi(Rest.Mid(0, HostLength).GetBuffer(0), 0), 0x80);
        return 1;
    }
    return 0;
}

// GetResourceString
// Walks a block of sixteen strings to the one asked for.
const FResourceString *GetResourceString(HINSTANCE Module, HRSRC Resource, UINT Id)
{
    HGLOBAL Block = LoadResource(Module, Resource);
    if (!Block)
        return 0;
    const FResourceString *String = (const FResourceString *)LockResource(Block);
    if (!String)
        return 0;
    const FResourceString *End =
        (const FResourceString *)((const ANSICHAR *)String + SizeofResource(Module, Resource));
    UINT Index = Id & 15;
    while (Index > 0 && String < End) {
        String = (const FResourceString *)((const TCHAR *)String + String->Length + 1);
        Index--;
    }
    if (String >= End)
        return 0;
    return String->Length ? String : 0;
}

// FindStringModule
// The first module whose string table has the string.
HINSTANCE FindStringModule(UINT Id, _WORD Language)
{
    const FResourceString *String = 0;
    INT Index = 0;
    HINSTANCE Module = GResourceModules.GetModule(Index);
    Index++;
    while (Module && !String) {
        HRSRC Resource = FindResourceExW(Module, STRING_TABLE, RESOURCE_ID((Id >> 4) + 1),
            Language);
        if (Resource) {
            String = GetResourceString(Module, Resource, Id);
            if (String)
                return Module;
        }
        Module = GResourceModules.GetModule(Index);
        Index++;
    }
    return 0;
}

// FWideString::FWideString
// A pointer below 64K is the number of a string resource.
FWideString::FWideString(const ANSICHAR *Source) : FWideStringBase(GetDefaultManager())
{
    if (!LoadIfId(Source))
        *this = Source;
}

// FWideString::Mid
FWideString FWideString::Mid(INT First, INT Count) const
{
    const TCHAR *Source = Text;
    INT Length = GetLength();
    if (First + Count > Length)
        Count = Length - First;
    if (First > Length)
        Count = 0;
    if (First == 0 && Count == Length)
        return *this;
    return FWideString(Source + First, Count, GetManager());
}

// CompareText
inline INT CompareText(const TCHAR *A, const TCHAR *B)
{
    return wcscmp(A, B);
}

// operator!=
bool operator!=(const FWideString &A, const ANSICHAR *B)
{
    FWideString Wide(B, A.GetManager());
    return CompareText(A.Text, Wide.Text) != 0;
}

// FWideString::FWideString
// The same with a manager.
FWideString::FWideString(const ANSICHAR *Source, FWideStringManager *Manager)
    : FWideStringBase(Manager)
{
    if (!LoadIfId(Source))
        *this = Source;
}

// FWideString::LoadIfId
inline bool FWideString::LoadIfId(const void *Source)
{
    bool bLoaded = false;
    if (Source && ((UINT)Source & 0xffff0000) == 0) {
        UINT Id = (_WORD)(UINT)Source;
        HINSTANCE Module = FindStringModule(Id, 0);
        if (Module)
            LoadString(Module, Id);
        bLoaded = true;
    }
    return bLoaded;
}

// FWideString::operator=
FWideString &FWideString::operator=(const ANSICHAR *Source)
{
    INT Length = Source ? MultiByteToWideChar(GGetCodePage(), 0, Source, -1, 0, 0) - 1 : 0;
    if (Length > 0) {
        TCHAR *Buffer = GetBuffer(Length);
        MultiByteToWideChar(GGetCodePage(), 0, Source, -1, Buffer, Length);
        SetLength(Length);
    } else
        Empty();
    return *this;
}

// FWideStringBase::Empty
void FWideStringBase::Empty()
{
    FWideStringHeader *Header = GetHeader();
    FWideStringManager *Manager = Header->Manager;
    if (Header->Length == 0)
        return;
    if (Header->IsLocked())
        SetLength(0);
    else {
        Header->Release();
        Attach(Manager->GetEmpty());
    }
}

// FWideStringBase::GrowForWrite
// Makes the text this string's own, with room for a length.
void FWideStringBase::GrowForWrite(INT Length)
{
    FWideStringHeader *Header = GetHeader();
    if (Header->Length > Length)
        Length = Header->Length;
    if (Header->IsShared())
        Fork(Length);
    else if (Header->Room < Length) {
        INT Room = Header->Room;
        if (Room > 1024)
            Room += 1024;
        else
            Room *= 2;
        if (Room < Length)
            Room = Length;
        Reallocate(Room);
    }
}

// FWideStringBase::CloneHeader
// Shares a text, or copies one that is locked or belongs to another manager.
FWideStringHeader *FWideStringBase::CloneHeader(FWideStringHeader *Header)
{
    FWideStringHeader *Copy;
    FWideStringManager *Manager = Header->Manager->Clone();
    if (!Header->IsLocked() && Manager == Header->Manager) {
        Copy = Header;
        Copy->AddOwner();
    } else {
        Copy = Manager->Allocate(Header->Length, sizeof(TCHAR));
        if (!Copy)
            ThrowNoMemory();
        Copy->Length = Header->Length;
        memcpy(Copy->GetText(), Header->GetText(), (Header->Length + 1) * sizeof(TCHAR));
    }
    return Copy;
}

// FWideString::LoadString
UBOOL FWideString::LoadString(HINSTANCE Module, UINT Id)
{
    HRSRC Resource = FindResourceW(Module, RESOURCE_ID((Id >> 4) + 1), STRING_TABLE);
    if (!Resource)
        return 0;
    const FResourceString *String = GetResourceString(Module, Resource, Id);
    if (!String)
        return 0;
    INT Length = String->Length;
    TCHAR *Buffer = GetBuffer(Length);
    memcpy(Buffer, String->Text, Length * sizeof(TCHAR));
    SetLength(Length);
    return 1;
}

// FWideStringBase::ThrowNoMemory
void FWideStringBase::ThrowNoMemory()
{
    ThrowResult(0x8007000e);
}

// FWideStringBase::Fork
// Gives this string a text of its own.
void FWideStringBase::Fork(INT Length)
{
    FWideStringHeader *Old = GetHeader();
    INT OldLength = Old->Length;
    FWideStringHeader *New = Old->Manager->Clone()->Allocate(Length, sizeof(TCHAR));
    if (!New)
        ThrowNoMemory();
    INT Count = (OldLength < Length ? OldLength : Length) + 1;
    memcpy(New->GetText(), Old->GetText(), Count * sizeof(TCHAR));
    New->Length = OldLength;
    Old->Release();
    Attach(New);
}

// FWideStringBase::Reallocate
void FWideStringBase::Reallocate(INT Length)
{
    FWideStringHeader *Old = GetHeader();
    FWideStringHeader *New = Old->Manager->Reallocate(Old, Length, sizeof(TCHAR));
    if (!New)
        ThrowNoMemory();
    Attach(New);
}

// Scaffolding for the link, not part of the unit.
void Driver_WebRequest(FUbiStats *Requests, const ANSICHAR **Addresses, FWebAddress *Out,
    UBOOL *Results)
{
    Results[0] = Requests[0].ParseAddress(Addresses[0], &Out[0]);
    Results[1] = Requests[1].ParseAddress(Addresses[1], &Out[1]);
}
