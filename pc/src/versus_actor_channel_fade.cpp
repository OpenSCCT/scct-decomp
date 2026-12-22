// versus_actor_channel_fade.cpp -- fading out a range of an actor's animation channels
#include "versus_build.h"
#include "versus_native_class_init.h"

template<class T> T *Cast(UObject *Object)
{
    if (Object) {
        for (UField *Type = Object->GetClass(); Type; Type = Type->SuperField)
            if (Type == T::StaticClass())
                return (T *)Object;
    }
    return 0;
}

inline FLOAT Abs(FLOAT A) { return A >= 0.f ? A : -A; }

// The state of one animation channel. Members the code here does not touch are unknown.
struct FMeshAnimChannel {
    BYTE unk_0[0xc];
    FLOAT AnimRate;
    BYTE unk_10[0x10];
    FLOAT unk_20;
    BYTE unk_24[0x2c];
    FLOAT BlendAlpha;
    BYTE unk_54[0x3c];
};

template<class T> class TChannelArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return Data[Index]; }
};

class USkeletalMeshInstance : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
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
    virtual void VirtualSlot62(INT Channel, INT Option2, INT Option3);  // vtable offset +0xf8

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UBOOL IsValidChannel(INT Channel) { return Channel >= 0 && Channel < Channels.Num(); }

    BYTE unk_28[0x100 - 0x28];
    TChannelArray<FMeshAnimChannel> Channels;
};

class AActor : public UObject {
public:
    void UnkFunc_109b04d0(INT First, INT Last, FLOAT Step);

    BYTE unk_28[0x1d4 - 0x28];
    UObject *MeshInstance;
};

// AActor::UnkFunc_109b04d0 -- moves the blend weight of channels First to Last - 1 towards zero.
// Once every weight is zero, the channels stop.
void AActor::UnkFunc_109b04d0(INT First, INT Last, FLOAT Step)
{
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    UBOOL bFaded = 1;
    for (INT i = First; i < Last; i++) {
        if (Instance->IsValidChannel(i) && Instance->Channels(i).BlendAlpha > 0.f) {
            FMeshAnimChannel &Channel = Instance->Channels(i);
            bFaded = 0;
            if (Abs(Channel.BlendAlpha) <= Step)
                Channel.BlendAlpha = 0.f;
            else
                Channel.BlendAlpha = 0.f > Channel.BlendAlpha ? Channel.BlendAlpha + Step
                                                              : Channel.BlendAlpha - Step;
        }
    }
    if (bFaded) {
        for (INT j = First; j < Last; j++) {
            if (Instance->IsValidChannel(j)) {
                FMeshAnimChannel &Channel = Instance->Channels(j);
                Channel.AnimRate = Channel.unk_20 * 0.f;
            }
            Instance->VirtualSlot62(j, 0, 0);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_ChannelFade(AActor *Actor, INT First, INT Last, FLOAT Step)
{
    Actor->UnkFunc_109b04d0(First, Last, Step);
}
