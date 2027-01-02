// subsystem_views.h -- USubsystem with its destructor
#ifndef CAMPAIGN_SOUND_SUBSYSTEM_VIEWS_H
#define CAMPAIGN_SOUND_SUBSYSTEM_VIEWS_H

#define CAMPAIGN_OBJECT_SUBSYSTEM_H     // this header takes the place of object/subsystem.h
#define UNREAL_SUBSYSTEM_H

#include "../object/object.h"

// An object that executes console commands.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) = 0;
};

// VIEW: part of USubsystem, to be joined with object/subsystem.h, which leaves the destructor to the compiler.
// Core.Subsystem: 0x2c bytes
class USubsystem : public UObject, public FExec {
public:
    virtual ~USubsystem() { ConditionalDestroy(); }
    virtual void Tick(FLOAT DeltaTime);     // 24
};

#endif // CAMPAIGN_SOUND_SUBSYSTEM_VIEWS_H
