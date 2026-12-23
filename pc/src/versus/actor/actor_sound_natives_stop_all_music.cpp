// w4_item_0018.cpp -- AActor::execStopAllMusic (Versus RVA 0x125dc0)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/output_device.h"
#include "../object/object.h"

struct FGuid;
struct FFrame;
class UStruct;
class UClass;
class USound;
class ULevel;
class UEngine;
class UAudioSubsystem;

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];

struct FFrame : public FOutputDevice {
    UStruct *Node;
    UObject *Object;
    BYTE    *Code;
    BYTE    *Locals;

    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_FLOAT_OPTX(Var, Def) FLOAT Var = Def; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class USubsystem : public UObject {
public:
    virtual ~USubsystem();
    virtual void Tick();
};

class UAudioSubsystem : public USubsystem {
public:
    virtual ~UAudioSubsystem();
    virtual void Init();
    virtual void SetViewport();
    virtual void VirtualSlot25();
    virtual void RegisterSound();
    virtual void UnregisterSound();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void PlayMusic();
    virtual void StopMusic(USound *Song, INT SongHandle, FLOAT FadeOutTime);
    virtual void StopAllMusic(FLOAT FadeOutTime);
};

class UEngine : public USubsystem {
public:
    BYTE             unk_28[0xc];
    UAudioSubsystem *Audio;
};

class ULevel : public UObject {
public:
    BYTE     unk_28[0xc8];
    UEngine *Engine;
};

class AActor : public UObject {
public:
    BYTE    unk_28[0x17c];
    ULevel *XLevel;

    ULevel *GetLevel() const { return XLevel; }

    DECLARE_NATIVE(execStopAllMusic)
};

// AActor::execStopAllMusic
void AActor::execStopAllMusic(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_OPTX(FadeOutTime, 0.0f);
    P_FINISH;

    UAudioSubsystem *Audio = GetLevel()->Engine->Audio;
    if (Audio)
        Audio->StopAllMusic(FadeOutTime);
}
