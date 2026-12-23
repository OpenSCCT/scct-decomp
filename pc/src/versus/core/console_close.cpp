// console_close.cpp -- the console window's control handler
#include "../build.h"
#include "../../unreal_types.h"
#include "core_globals.h"

extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(INT ExitCode);

// guess: asks the program to quit, once, when its console is closed
INT __stdcall ConsoleControlHandler(DWORD Type)
{
    if (!GIsRequestingExit) {
        PostQuitMessage(0);
        GIsRequestingExit = 1;
    }
    return 1;
}
