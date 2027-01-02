// viewport_exec.cpp -- UViewport::Exec, who gets to answer a console command
#include "viewport.h"
#include "../actor/controllers.h"
#include "../core/app_text.h"
#include "../input/input.h"
#include "../input/interactions.h"
#include "../render/render_device.h"

// UViewport::Exec
//
// Offers a console command to the input, the render device, EXEC, the console and the player in turn (slot 0 of the FExec
// table of UViewport; name from the Versus twin).
UBOOL UViewport::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (Input && Input->Exec(Cmd, Ar))
        return 1;
    if (!Actor)
        return 0;
    if (RenDev && RenDev->Exec(Cmd, Ar))
        return 1;
    if (ParseCommand(&Cmd, L"EXEC")) {
        TCHAR Filename[64];
        if (ParseToken(Cmd, Filename, 64, 0))
            ExecMacro(Filename, Ar);
        return 1;
    }
    if (Console && Console->ScriptConsoleExec(Cmd, Ar, (UObject *)Actor->Pawn))
        return 1;
    return UPlayer::Exec(Cmd, Ar) != 0;
}
