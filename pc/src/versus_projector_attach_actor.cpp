// versus_projector_attach_actor.cpp -- projecting on one actor
#include "versus_projector_attach_types.h"

struct FFrame {
    void Step(class UObject *Context, void *const Result);

    void *unk_0;                                            // the vtable
    void *Node;
    class UObject *Object;
    BYTE *Code;
};

class UObject {};
typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];

inline void FFrame::Step(UObject *Context, void *const Result)
{
    INT B = *Code++;
    (Context->*GNatives[B])(*this, Result);
}

// AProjector::AttachActor
void AProjector::AttachActor(AActor *Actor)
{
    if (!Actor)
        return;
    if (GClient && (!GClient->Projectors || !GClient->Engine->GRenDev->unk_58))
        return;
    if (!ProjTexture || Level->NetMode == 1)
        return;

    CalcMatrix();
    RenderInfo = new(TEXT("FProjectorRenderInfo")) FProjectorRenderInfo(this, 0.f);
    if (RenderInfo) {
        RenderInfo->AddReference();
        Actor->AttachProjector(this);
    }
}

// AProjector::execForceAttachProjectorOnActor
void AProjector::execForceAttachProjectorOnActor(FFrame &Stack, void *const Result)
{
    AActor *Actor = NULL;
    Stack.Step(Stack.Object, &Actor);
    Stack.Code++;
    AttachActor(Actor);
}

// Scaffolding for the link, not part of the unit. The second caller keeps values in registers
// across the call, as the retail one at 0x1b8241 does.
void Escape(void *);
void Driver_AttachActor()
{
    Escape(&GMalloc);
    Escape(&GClient);
    void (AProjector::*Method)(FFrame &, void *const) =
        &AProjector::execForceAttachProjectorOnActor;
    Escape(&Method);
}

INT Driver_AttachEach(AProjector **Projector, AActor **Actors, INT Count, INT Mode)
{
    INT Total = 0;
    for (INT i = 0; i < Count; i++) {
        AActor *Actor = Actors[i];
        if (Mode) {
            (*Projector)->bProjectOnBackfaces = 0;
            (*Projector)->AttachActor(Actor);
        }
        Total += Count + i + Mode;
    }
    return Total;
}
