// hud_remove_objective.cpp -- SBase.SHud RemoveObjective script native
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/output_device.h"
#include "../../object/object.h"
#include "../../core/containers.h"
#include "../../core/array_find.h"
#include "../../core/array_remove.h"

enum { INDEX_NONE = -1 };

struct FFrame;

typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];

struct FFrame : public FOutputDevice {
    void *Node;
    UObject *Object;
    BYTE *Code;
    BYTE *Locals;
    void Step(UObject *Context, void *const Result)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

// SBase.SHud as far as this native reads it.
class ASHud {
public:
    virtual ~ASHud();
    void execRemoveObjective(FFrame &Stack, void *const Result);

    BYTE unk_4[0x520];
    TArray<UObject *> unk_524;
};

#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// ASHud::execRemoveObjective
// guess: the parameter and the array elements are object references; the image shows only
// four-byte values compared for equality.
void ASHud::execRemoveObjective(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(UObject, Objective);
    P_FINISH;
    INT Index = unk_524.FindItemIndex(Objective);
    if (Index != INDEX_NONE)
        unk_524.Remove(Index);
}
