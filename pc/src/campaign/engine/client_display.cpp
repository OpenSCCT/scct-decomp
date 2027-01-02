// client_display.cpp -- UClient, its construction and what it passes on to the render devices
#include "client.h"
#include "engine.h"
#include "viewport.h"
#include "../core/app_text.h"
#include "../core/array_archive.h"
#include "../render/render_device.h"

// UClient::PostEditChange
//
// Keeps the brightness and the mip factor within their limits (slot 16 of UClient; the name is that of UObject's slot).
void UClient::PostEditChange()
{
    UObject::PostEditChange();
    Brightness = Clamp(Brightness, 0.f, 1.f);
    MipFactor = Clamp(MipFactor, -3.f, 3.f);
}

// UClient::Exec
//
// Runs the console commands BRIGHTNESS and CONTRAST (slot 31 of UClient; name from the Versus twin).
UBOOL UClient::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (ParseCommand(&Cmd, L"BRIGHTNESS")) {
        if (*Cmd == '+')
            Brightness = Brightness >= 0.9f ? 0.f : Brightness + 0.1f;
        else if (*Cmd)
            Brightness = Clamp(appAtof(Cmd), 0.f, 1.f);
        else
            Brightness = 0.5f;
        Engine->UpdateGamma();
        SaveConfig();
        return 1;
    } else if (ParseCommand(&Cmd, L"CONTRAST")) {
        if (*Cmd == '+')
            Contrast = Contrast >= 0.9f ? 0.f : Contrast + 0.1f;
        else if (*Cmd)
            Contrast = Clamp(appAtof(Cmd), 0.f, 2.f);
        else
            Contrast = 0.5f;
        Engine->UpdateGamma();
        SaveConfig();
        return 1;
    }
    return 0;
}

// UClient::Flush
//
// Lets the render device of every viewport drop what it keeps (slot 25 of UClient; name from the Versus twin).
void UClient::Flush(UBOOL bAllowPrecache)
{
    for (INT i = 0; i < Viewports.Num(); i++)
        if (Viewports(i)->RenDev)
            Viewports(i)->RenDev->Flush(Viewports(i));
}

// UClient::UpdateGamma
//
// Sets the gamma of every viewport again (slot 26 of UClient; name from the Versus twin).
void UClient::UpdateGamma()
{
    for (INT i = 0; i < Viewports.Num(); i++)
        if (Viewports(i)->RenDev)
            Viewports(i)->RenDev->SetGamma(Viewports(i), 0, 0);
}

// UClient::RestoreGamma
//
// Gives every viewport its own gamma back (slot 27 of UClient; name from the Versus twin).
void UClient::RestoreGamma()
{
    for (INT i = 0; i < Viewports.Num(); i++)
        if (Viewports(i)->RenDev)
            Viewports(i)->RenDev->RestoreGamma();
}

// UClient::UClient
//
// Makes the client known to the engine (stores the table of UClient; called by the constructor of UWindowsClient).
UClient::UClient()
{
    GClient = this;
}

// UClient::Serialize
//
// Adds the list of viewports to what UObject stores (slot 10 of UClient; the name is that of UObject's slot).
void UClient::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << Viewports;
}
