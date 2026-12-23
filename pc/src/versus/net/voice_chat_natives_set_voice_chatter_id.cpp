// w4_item_0023.cpp -- Versus work item 0023 (APlayerController::execSetVoiceChatterId)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../sound/audio_subsystem.h"

struct FGuid;
struct FFrame;

#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];

struct FFrame : public FOutputDevice {
    class UStruct *Node;
    UObject       *Object;
    BYTE          *Code;
    BYTE          *Locals;

    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class UEngine : public USubsystem {
public:
    virtual ~UEngine();

    BYTE             unk_28[0xc];
    UAudioSubsystem *Audio;
};

class ULevel : public UObject {
public:
    virtual ~ULevel();

    BYTE     unk_28[0xc8];
    UEngine *Engine;
};

class AActor : public UObject {
public:
    virtual ~AActor();

    BYTE    unk_28[0x17c];
    ULevel *XLevel;
};

class AController : public AActor {
public:
    virtual ~AController();
};

class APlayerController : public AController {
public:
    virtual ~APlayerController();

    DECLARE_NATIVE(execSetVoiceChatterId)
};

// APlayerController::execSetVoiceChatterId (RVA 0x1267c0)
void APlayerController::execSetVoiceChatterId(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Id);
    P_FINISH;
    if (XLevel->Engine->Audio) {
        XLevel->Engine->Audio->SetVoiceChatterId(Id);
    }
}
