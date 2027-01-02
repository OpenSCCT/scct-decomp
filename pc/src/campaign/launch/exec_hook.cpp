// exec_hook.cpp -- the making of the object that serves the console commands of the launcher
//
// The names of the functions are those of Versus.
#include "exec_hook.h"

// FExecHook::FExecHook: there is no window with the preferences yet. The name is that of Versus.
FExecHook::FExecHook()
    : Preferences(0)
{
}

// FExecHook::NotifyDestroy: forgets the window with the preferences when it closes. The name is that of Versus.
void FExecHook::NotifyDestroy(void *Source)
{
    if (Source == Preferences)
        Preferences = 0;
}
