#ifndef VERSUS_MENUS_MGM_AUDIO_H
#define VERSUS_MENUS_MGM_AUDIO_H

#include "../object/native_subsystem.h"

class UViewport;
class USound;

class UAudioSubsystem : public USubsystem {
public:
    virtual void VirtualSlot23();
    virtual void SetViewport(UViewport *Viewport);
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual UBOOL PlaySound(AActor *Actor, INT Id, USound *Sound, const FVector &Location,
                            FLOAT Volume, FLOAT Radius, FLOAT Pitch, INT Flags,
                            FLOAT FadeDuration, FLOAT Priority, INT Bone);
    virtual void StopSound(AActor *Actor, USound *Sound);
};

class UClient;
class UEngine : public USubsystem {
public:
    BYTE Unknown28[0x30 - 0x28];
    UClient *Client;
    UAudioSubsystem *Audio;
};

#endif
