// versus_windows_chat_commands.cpp -- the console commands an online player may always give
#include "versus_core_misc.h"

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);

// UnkFunc_10b0f530: whether the text is one of the chat and server commands, or one of the
// anti-cheat service's, whose names begin with PB_.
UBOOL __stdcall UnkFunc_10b0f530(void *unk_0, const TCHAR *Cmd)
{
    if (ParseCommand(&Cmd, L"VER") || ParseCommand(&Cmd, L"SHOT") || ParseCommand(&Cmd, L"SAY")
        || ParseCommand(&Cmd, L"TEAMSAY") || ParseCommand(&Cmd, L"KICK")
        || ParseCommand(&Cmd, L"BAN"))
        return 1;
    ParseCommand(&Cmd, L"ADMIN");
    if ((INT)wcslen(Cmd) >= 3 && (Cmd[0] == 'P' || Cmd[0] == 'p')
        && (Cmd[1] == 'B' || Cmd[1] == 'b') && Cmd[2] == '_')
        return 1;
    return 0;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_ChatCommands(const TCHAR *A, const TCHAR *B)
{
    return UnkFunc_10b0f530(0, A) + UnkFunc_10b0f530(0, B);
}
