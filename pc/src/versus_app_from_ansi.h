// versus_app_from_ansi.h -- the engine's inline conversion of ANSI text
//
// The body is that of appFromAnsi, the unit versus-vd-141a0. Some callers have it inlined, others
// call appFromAnsi, and FUbiClient::PlayerJoined does both: guess: two functions with one body.
// This one's name is ours.
#ifndef VERSUS_APP_FROM_ANSI_H
#define VERSUS_APP_FROM_ANSI_H

#include "unreal_types.h"

#define NUM_STATIC_STRINGS 256             // a power of two
#define STATIC_STRING_SIZE 1024

extern TCHAR GStaticStrings[NUM_STATIC_STRINGS][STATIC_STRING_SIZE];
extern DWORD GStaticStringIndex;

// The next of the shared string buffers, emptied.
inline TCHAR *appStaticString1024()
{
    TCHAR *Result = GStaticStrings[GStaticStringIndex++ & (NUM_STATIC_STRINGS - 1)];
    Result[0] = 0;
    return Result;
}

inline TCHAR *__cdecl appAnsiToText(const ANSICHAR *Str, TCHAR *UCh)
{
    if (!Str)
        return 0;
    TCHAR *UserBuffer = UCh;
    if (!UCh)
        UCh = appStaticString1024();
    INT i;
    for (i = 0; (UserBuffer || i < STATIC_STRING_SIZE - 1) && Str[i]; i++)
        UCh[i] = (BYTE)Str[i];
    UCh[i] = 0;
    return UCh;
}

#endif
