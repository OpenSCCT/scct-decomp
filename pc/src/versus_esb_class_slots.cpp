// versus_esb_class_slots.cpp -- drawing, saving and updating the soft bodies
#include "versus_esb_classes.h"

// The transforms of the render interface, as far as they are used here
class FRenderInterfaceTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
};

class FRenderInterface {
public:
    void SetTransform(INT Type, const FMatrix &Matrix) { Target->SetTransform(this, Type, Matrix); }

    BYTE unk_0[0x14];
    FRenderInterfaceTarget *Target;
};

// UESBRope::Render
void UESBRope::Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                      FDynamicLightList *Lights, TList<FProjectorRenderInfo *> *Projectors,
                      FRenderInterface *RI)
{
    FMatrix LocalToWorld;
    RI->SetTransform(0, Owner->LocalToWorld(LocalToWorld));
    UESoftBody::Render(DynamicActor, SceneNode, Lights, Projectors, RI);
    RenderStreams(&VertexStream, &IndexBuffer, DynamicActor, SceneNode, Lights, Projectors, RI);
}

// UESBPatch::Render
void UESBPatch::Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                       FDynamicLightList *Lights, TList<FProjectorRenderInfo *> *Projectors,
                       FRenderInterface *RI)
{
    FMatrix LocalToWorld;
    RI->SetTransform(0, Owner->LocalToWorld(LocalToWorld));
    UESoftBody::Render(DynamicActor, SceneNode, Lights, Projectors, RI);
    RenderStreams(&VertexStream, &IndexBuffer, DynamicActor, SceneNode, Lights, Projectors, RI);
}

// UESBRope::SerializeStreams: only an archive that neither loads nor saves sees the render data
void UESBRope::SerializeStreams(FArchive &Ar)
{
    if (!Ar.IsSaving() && !Ar.IsLoading())
        Ar << VertexStream << IndexBuffer;
}

// UESBPatch::SerializeStreams
void UESBPatch::SerializeStreams(FArchive &Ar)
{
    if (!Ar.IsSaving() && !Ar.IsLoading())
        Ar << VertexStream << IndexBuffer;
}

// UESBRope::Update
void UESBRope::Update(FLOAT NewDeltaTime)
{
    UESoftBody::Update(NewDeltaTime);
    BuildRenderData();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_EsbSlots(EInternal *Memory)
{
    Escape(new (Memory) UESBRope);
    Escape(new (Memory + 0x100) UESBPatch);
}
