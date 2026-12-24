// viewport_command.cpp -- UViewport::Exec, the viewport's console commands

#include "../build.h"
#include "viewport_command_types.h"

// UViewport::Exec: every command answers 1 except REND, which answers 0.
//
// LANSPEED stores into the configured internet speed, just as NETSPEED does.
UBOOL UViewport::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if ((Input && Input->Exec(Cmd, Ar)) || (RenDev && RenDev->Exec(Cmd, Ar)))
        return 1;

    if (ParseCommand(&Cmd, L"ISFULLSCREEN")) {
        Ar.Log(IsFullscreen() ? L"true" : L"false");
        return 1;
    } else if (ParseCommand(&Cmd, L"GETPING")) {
        Ar.Logf(L"0");
        return 1;
    } else if (ParseCommand(&Cmd, L"INJECT")) {
        UNetDriver *Driver = Actor->GetLevel()->NetDriver;
        if (Driver && Driver->ServerConnection) {
            Ar.Logf(L"Injecting: %s", Cmd);
            Driver->ServerConnection->Logf(Cmd);
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"NETSPEED")) {
        INT Rate = appAtoi(Cmd);
        UNetDriver *Driver = Actor->GetLevel()->NetDriver;
        GetDefault<UPlayer>()->ConfiguredInternetSpeed = Rate;
        GetDefault<UPlayer>()->SaveConfig();
        if (Rate >= 500 && Driver && Driver->ServerConnection
            && !Driver->ServerConnection->URL.HasOption(L"LAN")) {
            Driver->ServerConnection->CurrentNetSpeed = Min(Rate, Driver->MaxClientRate);
            CurrentNetSpeed = Driver->ServerConnection->CurrentNetSpeed;
            Driver->ServerConnection->Logf(L"NETSPEED %i", Rate);
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"LANSPEED")) {
        INT Rate = appAtoi(Cmd);
        UNetDriver *Driver = Actor->GetLevel()->NetDriver;
        GetDefault<UPlayer>()->ConfiguredInternetSpeed = Rate;
        GetDefault<UPlayer>()->SaveConfig();
        if (Rate >= 500 && Driver && Driver->ServerConnection
            && Driver->ServerConnection->URL.HasOption(L"LAN")) {
            Driver->ServerConnection->CurrentNetSpeed = Min(Rate, Driver->MaxClientRate);
            CurrentNetSpeed = Driver->ServerConnection->CurrentNetSpeed;
            Driver->ServerConnection->Logf(L"NETSPEED %i", Rate);
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"SHOWALL")) {
        for (INT i = 0; i < Actor->GetLevel()->Actors.Num(); i++)
            if (Actor->GetLevel()->Actors(i))
                Actor->GetLevel()->Actors(i)->bHidden = 0;
        return 1;
    } else if (ParseCommand(&Cmd, L"REPORT")) {
        FStringOutputDevice Report;
        Report.Log(L"Report:\r\n");
        // The date and time of the retail build.
        Report.Logf(L"   Version: %s %s\r\n", appFromAnsi("May  4 2005"), appFromAnsi("10:18:49"));
        Report.Logf(L"   Player class: %s\r\n", Actor->GetClass()->GetName());
        Report.Logf(L"   URL: %s\r\n", *Actor->GetLevel()->URL.String());
        Report.Logf(L"   Location: %i %i %i\r\n", (INT)Actor->Location.X, (INT)Actor->Location.Y,
                    (INT)Actor->Location.Z);
        if (!Actor->Level->Game) {
            Report.Logf(L"   Network client\r\n");
        } else {
            Report.Logf(L"   Game class: %s\r\n", Actor->Level->Game->GetClass()->GetName());
            Report.Logf(L"   Difficulty: %i\r\n", Actor->Level->Game->GameDifficulty);
        }
        const FString &Text = Report;
        appClipboardCopy(*Text);
        return 1;
    } else if (ParseCommand(&Cmd, L"SHOT")) {
        FMemMark Mark(GMem);
        FColor *Pixels = new(GMem, SizeX * SizeY) FColor;
        RenDev->ReadPixels(this, Pixels);
        appCreateBitmap(L"Shot", SizeX, SizeY, (DWORD *)Pixels, GFileManager);
        Mark.Pop();
        return 1;
    } else if (ParseCommand(&Cmd, L"REND")) {
        return 0;
    } else if (ParseCommand(&Cmd, L"CINEMATICS")) {
        if (appStrlen(Cmd))
            bLetterBox = appAtoi(Cmd);
        else
            bLetterBox = !bLetterBox;
        return 1;
    } else if (ParseCommand(&Cmd, L"CINEMATICSRATIO")) {
        DesiredAspectRatio = appAtof(Cmd);
        return 1;
    } else if (ParseCommand(&Cmd, L"FIXEDVISIBILITY")) {
        Actor->UseFixedVisibility = !Actor->UseFixedVisibility;
        if (Actor->UseFixedVisibility) {
            AActor *ViewActor = Actor;
            Actor->FixedLocation = Actor->Location;
            Actor->FixedRotation = Actor->Rotation;
            Actor->PlayerCalcView(ViewActor, Actor->FixedLocation, Actor->FixedRotation, 1);
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"TOGGLEREFRAST")) {
        bUseReferenceRasterizer = !bUseReferenceRasterizer;
        RenDev->SetRes(this, SizeX, SizeY, IsFullscreen(), 0, 1);
        return 1;
    } else if (ParseCommand(&Cmd, L"EXEC")) {
        TCHAR Filename[1024];
        if (ParseToken(Cmd, Filename, 1024, 0))
            ExecMacro(Filename, Ar);
        return 1;
    } else if (Console && Console->ScriptConsoleExec(Cmd, Ar, Actor->Pawn)) {
        return 1;
    } else if (UPlayer::Exec(Cmd, Ar)) {
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_ViewportExec(void *Mem)
{
    Escape(new (Mem) UViewport);
}

// The bodies follow the retail functions at the addresses given. They give UViewport::Exec
// retail's register conventions. Never a unit of its own.

// The link reads the functions below as context. Other sources record them.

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
