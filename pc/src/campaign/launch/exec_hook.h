// exec_hook.h -- FExecHook, which takes the console commands that only the launcher can serve
//
// The name of the class is that of Versus, where it was invented after the role.
#ifndef CAMPAIGN_LAUNCH_EXEC_HOOK_H
#define CAMPAIGN_LAUNCH_EXEC_HOOK_H

#include "../core/notify_hook.h"
#include "../object/subsystem.h"

class WConfigProperties;

class FExecHook : public FExec, public FNotifyHook {
public:
    WConfigProperties *Preferences;             // the open window with the preferences

    FExecHook();                                                        // 0x7e20
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);            // 0x14190
    virtual void NotifyDestroy(void *Source);                           // 0x7e40
};

void LaunchMplayer();                           // 0x14e10, name invented

#endif // CAMPAIGN_LAUNCH_EXEC_HOOK_H
