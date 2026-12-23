// versus_launch_exec_hook.h -- the object that takes the launcher's console commands
#ifndef VERSUS_LAUNCH_EXEC_HOOK_H
#define VERSUS_LAUNCH_EXEC_HOOK_H

#include "versus_core_exec.h"
#include "versus_core_notify_hook.h"

class WConfigProperties;

// It owns the preferences window. The class name follows the role.
class FExecHook : public FExec, public FNotifyHook {
public:
    WConfigProperties *Preferences;

    FExecHook() : Preferences(0) {}
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    virtual void NotifyDestroy(void *Src);
};

#endif
