// viewport_command_link.cpp -- what the console commands of a viewport call, as link context
//
// The bodies follow the retail functions at the addresses given. They give UViewport::Exec
// retail's register conventions. Never a unit of its own.
#include "../build.h"
#include "viewport_command_types.h"

// FURL::HasOption, 0x134550
__declspec(noinline) UBOOL FURL::HasOption(const TCHAR *Test) const
{
    for (INT i = 0; i < Op.Num(); i++) {
        if (appStricmp(*Op(i), Test) == 0)
            return 1;
    }
    return 0;
}

// The memory stack's operator new, 0x9e4d0
__declspec(noinline) void *operator new(unsigned int Size, FMemStack &Mem, INT Count, INT Align)
{
    INT AllocSize = Size * Count;
    BYTE *Result = (BYTE *)(((INT)Mem.Top + (Align - 1)) & ~(Align - 1));
    Mem.Top = Result + AllocSize;
    if (Mem.Top > Mem.End) {
        Mem.AllocateNewChunk(AllocSize + Align);
        Result = (BYTE *)(((INT)Mem.Top + (Align - 1)) & ~(Align - 1));
        Mem.Top = Result + AllocSize;
    }
    return Result;
}

UBOOL ParseLine(const TCHAR **Stream, TCHAR *Result, INT MaxLen, UBOOL Exact);
void AddRoot(UObject *Object);
void RemoveRoot(UObject *Object);
class UTextBuffer : public UObject {
public:
    BYTE    unk_28[0x34 - 0x28];
    FString Text;
};
UTextBuffer *ImportText(ULevel *Level, const TCHAR *Filename);

// FAKEMATCH: the original is UViewport::ExecMacro, 0x10bb40, whose import and root set calls are
// written out in engine/viewport_exec_macro.cpp.
__declspec(noinline) void UViewport::ExecMacro(const TCHAR *Filename, FOutputDevice &Ar)
{
    UTextBuffer *Text = ImportText(Actor->XLevel, Filename);
    if (Text) {
        AddRoot(Text);
        TCHAR Temp[256];
        const TCHAR *Data = *Text->Text;
        while (ParseLine(&Data, Temp, 256, 0))
            Exec(Temp, Ar);
        RemoveRoot(Text);
        delete Text;
    } else {
        Ar.Logf(L"Can't find file '%s'", Filename);
    }
}

extern "C" {
__declspec(dllimport) void *__stdcall GetActiveWindow();
__declspec(dllimport) int __stdcall OpenClipboard(void *Window);
__declspec(dllimport) int __stdcall EmptyClipboard();
__declspec(dllimport) int __stdcall CloseClipboard();
__declspec(dllimport) void *__stdcall SetClipboardData(unsigned int Format, void *Memory);
__declspec(dllimport) void *__stdcall GlobalAlloc(unsigned int Flags, DWORD Bytes);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
}

// FString::operator+=, 0x4930
__declspec(noinline) FString &FString::operator+=(const TCHAR *Text)
{
    if (*Text) {
        if (ArrayNum) {
            INT Index = ArrayNum - 1;
            FArray::Add(appStrlen(Text), sizeof(TCHAR));
            wcscpy((TCHAR *)Data + Index, Text);
        } else {
            FArray::Add(appStrlen(Text) + 1, sizeof(TCHAR));
            wcscpy((TCHAR *)Data, Text);
        }
    }
    return *this;
}

// FString::operator!=, 0x92bf0
__declspec(noinline) UBOOL FString::operator!=(const FString &Other) const
{
    return appStricmp(**this, *Other) != 0;
}

// FURL::String, 0x134050
__declspec(noinline) FString FURL::String(UBOOL bFullyQualified) const
{
    FString Result;
    if (appStricmp(*Protocol, *DefaultProtocol) != 0 || bFullyQualified) {
        Result += *Protocol;
        Result += L":";
        if (Host != DefaultHost)
            Result += L"//";
    }
    if (appStricmp(*Host, *DefaultHost) != 0 || Port != DefaultPort) {
        Result += *Host;
        if (Port != DefaultPort) {
            Result += L":";
            Result += *FString::Printf(L"%i", Port);
        }
        Result += L"/";
    }
    if (Map.Num())
        Result += *Map;
    for (INT i = 0; i < Op.Num(); i++) {
        Result += L"?";
        Result += *Op(i);
    }
    if (Portal.Num()) {
        Result += L"#";
        Result += *Portal;
    }
    return Result;
}

// appClipboardCopy, 0xdc40
__declspec(noinline) void appClipboardCopy(const TCHAR *Str)
{
    if (OpenClipboard(GetActiveWindow())) {
        EmptyClipboard();
        void *Memory = GlobalAlloc(0x2000, sizeof(TCHAR) * (appStrlen(Str) + 1));
        wcscpy((TCHAR *)Memory, Str);
        SetClipboardData(13, Memory);
        CloseClipboard();
    }
}
