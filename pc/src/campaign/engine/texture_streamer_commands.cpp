// texture_streamer_commands.cpp -- the console command of the texture streamer
#include "../core/app_text.h"
#include "texture_stream_views.h"

// UTexStreamer::Exec: DLFREEMEM gives the memory for texels back. The name of the function is that of all functions
// for console commands.
UBOOL UTexStreamer::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    const TCHAR *Str = Cmd;
    UBOOL bResult = 1;
    if (ParseCommand(&Str, L"DLFREEMEM"))
        Pack.Exit(1);
    else
        bResult = 0;
    return bResult;
}
