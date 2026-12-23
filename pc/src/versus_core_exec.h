// versus_core_exec.h -- FExec, the interface of everything that takes console commands
#ifndef VERSUS_CORE_EXEC_H
#define VERSUS_CORE_EXEC_H

#include "unreal_types.h"

class FOutputDevice;

class FExec {
public:
    // Runs the command and says whether it was one of its own.
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

#endif // VERSUS_CORE_EXEC_H
