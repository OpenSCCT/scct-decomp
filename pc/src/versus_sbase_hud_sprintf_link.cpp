// versus_sbase_hud_sprintf_link.cpp -- appSprintf for the link of the HUD functions
//
// Never a unit of its own. The body is that of the unit recorded at 0xf4f0; with it the link knows
// which registers a call leaves alone.
#include "versus_build.h"
#include "unreal_types.h"

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Dest, unsigned int Count,
                                                         const TCHAR *Format, char *Args);

// appSprintf
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...)
{
    return _vsnwprintf(Dest, 1024, Format, (char *)(&Format + 1));
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Value);
void Driver_HudSprintf()
{
    INT (__cdecl *Function)(TCHAR *, const TCHAR *, ...) = &appSprintf;
    Escape(&Function);
}
