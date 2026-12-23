// w4_item_0020.cpp -- Versus AActor::execGetSoundDuration (RVA 0x126440)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"

struct FGuid;
struct FFrame;

#define RESULT_DECL void *const Result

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

#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class USound : public UObject {
public:
    virtual ~USound();
    virtual FLOAT GetDuration();
};

class AActor : public UObject {
public:
    void execGetSoundDuration(FFrame &Stack, RESULT_DECL);
};

// AActor::execGetSoundDuration
void AActor::execGetSoundDuration(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(USound, Sound);
    P_FINISH;
    if (Sound) {
        *(FLOAT *)Result = Sound->GetDuration();
    } else {
        *(FLOAT *)Result = 0.0f;
    }
}
