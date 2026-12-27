// engine_object_slots.cpp -- small virtual functions of the engine's own classes
//
// Each class is known by the destructor that installs the vtable. The slot names are the ones the
// callers' headers use; only the methods defined here and the members they touch are declared.
#include "../materials/texture_layout.h"
#include "../engine/engine_globals.h"
#include "../render/render_globals.h"
#include "controller.h"
#include "actor.h"
#include "pawn.h"

struct FDynamicActor;
class FLevelSceneNode;
class FRenderInterface;

// The primitive all projectors share. AProjector::GetPrimitive makes it.
class UProjectorPrimitive : public UObject {
public:
    virtual void Destroy();
};

class UClient : public UObject {
public:
    virtual void Destroy();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void UpdateGamma();         // slot 24
    virtual void RestoreGamma();
};

class UEngine : public UObject {
public:
    virtual void UpdateGamma();
    virtual void RestoreGamma();
    virtual FLOAT GetMaxTickRate();     // slot 40

    BYTE unk_28[0x30 - 0x28];
    UClient *Client;                    // +0x30
};

class UParticleEmitter : public UObject {
public:
    virtual INT RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                                void *Lights, FRenderInterface *RI);    // slot 31

    BYTE unk_28[0x1e4 - 0x28];
    DWORD TriggerDisabled : 1;          // +0x1e4
    DWORD ResetOnTrigger : 1;
    DWORD Initialized : 1;
    DWORD Inactive : 1;
};

// UEngine::UpdateGamma
void UEngine::UpdateGamma()
{
    if (Client)
        Client->UpdateGamma();
}

// UEngine::RestoreGamma
void UEngine::RestoreGamma()
{
    if (Client)
        Client->RestoreGamma();
}

// UEngine::GetMaxTickRate: no limit.
FLOAT UEngine::GetMaxTickRate()
{
    return 0.f;
}

// UProjectorPrimitive::Destroy
void UProjectorPrimitive::Destroy()
{
    GProjectorPrimitive = 0;
    UObject::Destroy();
}

// UClient::Destroy
void UClient::Destroy()
{
    GClient = 0;
    UObject::Destroy();
}

// AController::GetViewTarget: the controller's pawn, or the controller itself without one.
AActor *AController::GetViewTarget()
{
    if (Pawn)
        return (AActor *)Pawn;
    return this;
}

// UParticleEmitter::RenderParticles: the base emitter has nothing to draw.
INT UParticleEmitter::RenderParticles(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                                      void *Lights, FRenderInterface *RI)
{
    Inactive = 0;
    return 0;
}
