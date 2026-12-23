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
