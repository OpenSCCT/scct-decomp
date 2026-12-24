// window_manager.h -- UWindowManager: prepares the windows of the program and deletes the closed ones
#ifndef CAMPAIGN_WINDOW_WINDOW_MANAGER_H
#define CAMPAIGN_WINDOW_WINDOW_MANAGER_H

#include "../object/class.h"
#include "../object/subsystem.h"

extern TCHAR GPackage[];

// Window.WindowManager: 0x2c bytes, 25 virtual functions
class UWindowManager : public USubsystem {
public:
    DECLARE_LAZY_CLASS_IN(UWindowManager, GPackage)

    UWindowManager();                                       // 0x405cb0
    virtual ~UWindowManager() { ConditionalDestroy(); }     // 0x406700
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar) { return 0; }   // 0x4066f0
    virtual void Destroy();                                 // 0x407c70
    virtual void Serialize(FArchive &Ar);                   // 0x406740
    virtual void Tick(FLOAT DeltaTime);                     // 0x4067a0
};

extern UWindowManager *GWindowManager;                      // 0x11230578, name invented

void InitWindowing();                                       // 0x407a80, name invented

#endif // CAMPAIGN_WINDOW_WINDOW_MANAGER_H
