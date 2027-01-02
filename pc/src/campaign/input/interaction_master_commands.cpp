// interaction_master_commands.cpp -- how the master of the interactions runs a console command
#include "interaction_views.h"
#include "../core/app_text.h"
#include "../netz/coop_messages.h"

extern UBOOL GIsCoopClient();                       // 0x5ba80: whether the commands go to the host, a guess

// A short console command as it goes to the host. The name is invented.
struct FCoopConsoleCommand {
    ANSICHAR Text[24];
};

// UInteractionMaster::Exec: hands a console command to the first viewport, or to the host of a co-op game
UBOOL CInteractionMasterNatives::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (Client && Client->Viewports.Num()) {
        if (GIsCoopClient()) {
            if (appStrlen(Cmd) < 32) {
                ANSICHAR Text[32];
                appStrcpy(Text, appToAnsi(Cmd));
                FCoopConsoleCommand Command;
                appMemset(&Command, 0, sizeof(Command));
                memcpy(Command.Text, Text, appStrlen(Text));
                SendCoopMessage(2, &Command);
            }
            return 1;
        }
        return Client->Viewports(0)->Exec(Cmd, Ar);
    }
    return 0;
}
