// w4_item_0002.cpp -- Versus work item 0002 (AActor animation natives and PlayAnim)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/unknown.h"
#include "../lib/crt/kept_text.h"
#include "../core/containers.h"

struct FGuid;

#include "../core/name_table.h"
#include "../object/object.h"
#include "actor.h"
#include "../script/frame.h"

#define P_FINISH Stack.Code++

class UMeshInstance;

class UMesh : public UObject
{
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class UMeshInstance : public UObject
{
public:
    virtual void MeshInstSlot22();
    virtual void MeshInstSlot23();
    virtual void MeshInstSlot24();
    virtual void MeshInstSlot25();
    virtual void MeshInstSlot26();
    virtual void MeshInstSlot27();
    virtual void MeshInstSlot28();
    virtual void MeshInstSlot29();
    virtual void MeshInstSlot30();
    virtual void MeshInstSlot31();
    virtual void MeshInstSlot32();
    virtual void MeshInstSlot33();
    virtual void MeshInstSlot34();
    virtual void MeshInstSlot35();
    virtual void MeshInstSlot36();
    virtual void PlayAnim(INT Channel, FName SequenceName, FLOAT Rate, FLOAT TweenTime,
                          UBOOL bLoop, UBOOL bBackwards, UBOOL bContinueAtFrame, INT Extra);
};

// Empty wide string literal placed in writable .data/.bss by VC7.0 in retail.

// AActor::execPollFinishAnim (RVA 0x1234a0)
// Polls CheckAnimFinished for the latent animation channel stored in LatentFloat.
void AActor::execPollFinishAnim(FFrame &Stack, RESULT_DECL)
{
    if (AnimationFinished((INT)LatentFloat))
    {
        GetStateFrame()->LatentAction = 0;
    }
}

// AActor::execGetMeshName (RVA 0x1234f0)
// Returns the Mesh object's name as an FString, or an empty string if Mesh is null.
void AActor::execGetMeshName(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if (Mesh)
    {
        *(FString *)Result = FString(Mesh->GetName());
    }
    else
    {
        *(FString *)Result = FString(EmptyMeshName);
    }
}

// AActor::PlayAnim (RVA 0x123590)
// Plays an animation on MeshInstance, updating animation replication flags if enabled.
void AActor::PlayAnim(INT Channel, FName SequenceName, FLOAT Rate, FLOAT TweenTime,
                      UBOOL bLoop, UBOOL bBackwards, UBOOL bContinueAtFrame, INT Extra)
{
    if (Mesh)
    {
        Mesh->MeshGetInstance(this);
        if (bReplicateAnimations)
        {
            if (SimAnim.AnimLoop & 0x80)
            {
                SimAnim.AnimLoop = (BYTE)bLoop;
            }
            else
            {
                SimAnim.AnimLoop = (BYTE)bLoop | 0x80;
            }
            bNetDirty = 1;
        }
        MeshInstance->PlayAnim(Channel, SequenceName, Rate, TweenTime,
                               bLoop, bBackwards, bContinueAtFrame, Extra);
    }
}
