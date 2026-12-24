// subsystem.h -- USubsystem and FExec
#ifndef CAMPAIGN_OBJECT_SUBSYSTEM_H
#define CAMPAIGN_OBJECT_SUBSYSTEM_H

#define UNREAL_SUBSYSTEM_H              // this header takes the place of unreal_subsystem.h

#include "object.h"

// An object that executes console commands.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

// Core.Subsystem: 0x2c bytes, 25 virtual functions, and the FExec vtable at 0x28
class USubsystem : public UObject, public FExec {
public:
    virtual void Tick(FLOAT DeltaTime);     // 24; the name comes from the Versus executable
};

#endif // CAMPAIGN_OBJECT_SUBSYSTEM_H
