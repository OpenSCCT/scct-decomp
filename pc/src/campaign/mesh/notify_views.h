// notify_views.h -- what animations do at certain times of their own
//
// VIEW: part of UAudioSubsystem, to be joined with sound/audio_subsystem.h, and the notifications of Engine.
#ifndef CAMPAIGN_MESH_NOTIFY_VIEWS_H
#define CAMPAIGN_MESH_NOTIFY_VIEWS_H

#include "skeletal_views.h"
#include "../core/app_strings.h"
#include "../engine/client.h"
#include "../engine/editor_globals.h"
#include "../engine/engine.h"
#include "../level/level.h"
#include "../object/subsystem.h"

class USound;
class UViewport;

// Engine.AudioSubsystem: 0x2c bytes, 105 virtual functions
class UAudioSubsystem : public USubsystem {
public:
    virtual void VirtualSlot25();
    virtual void SetViewport(UViewport *Viewport);                                          // 26
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    // Plays a sound of an animation. The name is invented, the parameters are those of UAnimNotify_Sound::Notify.
    virtual void PlayNotifySound(AActor *Actor, USound *Sound, BYTE unk3, BYTE unk4, INT unk5, BYTE unk6, INT NotifyChannel,
                                 INT NotifyObject);                                         // 82
};

// Engine.AnimNotify: 0x30 bytes, 26 virtual functions
class UAnimNotify : public UObject {
public:
    INT   unk_28;
    DWORD unk_2c_0 : 1;
    DWORD unk_2c_1 : 1;

    // What happens when the animation comes to the time. The name is that of Versus.
    virtual void Notify(USkeletalMeshInstance *Instance, AActor *Owner);                    // 24
};

// Engine.AnimNotify_Script: 0x38 bytes. Calls a function of the actor.
class UAnimNotify_Script : public UAnimNotify {
public:
    FName NotifyName;                       // 0x30
    DWORD bNotifyController : 1;            // 0x34, the controller of the actor takes its place; the name is invented

    virtual void Notify(USkeletalMeshInstance *Instance, AActor *Owner);                    // 24, 0xe89b0
};

// Engine.AnimNotify_Sound: 0x44 bytes. Plays a sound at the actor.
class UAnimNotify_Sound : public UAnimNotify {
public:
    UObject *Sound;                         // 0x30
    BYTE     unk_34;
    INT      unk_38;
    BYTE     unk_3c;
    DWORD    unk_40_0 : 1;

    virtual void Notify(USkeletalMeshInstance *Instance, AActor *Owner);                    // 24, 0xd7320
};

#endif // CAMPAIGN_MESH_NOTIFY_VIEWS_H
