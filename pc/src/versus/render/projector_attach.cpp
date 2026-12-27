// projector_attach.cpp -- projecting on the level and on the actors in a projector's way

#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "projector_attach_level.h"

// AProjector::Attach
void AProjector::Attach()
{
    if (GClient && (!GClient->Projectors || !GClient->Engine->GRenDev->unk_58))
        return;
    if (!ProjTexture || Level->NetMode == 1)
        return;

    CalcMatrix();
    RenderInfo = new(TEXT("FProjectorRenderInfo")) FProjectorRenderInfo(this, 0.f);
    if (!RenderInfo)
        return;
    RenderInfo->AddReference();
    appCycles();

    if (bDynamicAttach) {
        XLevel->DynamicAttachProjectors.AddItem(RenderInfo->AddReference());
    } else {
        if (bProjectBSP) {
            FIndexList Nodes;
            Level->XLevel->Model->ConvexVolumeMultiCheck(Box, FrustumPlanes, 6, Rotation.Vector(),
                                                         Nodes);
            for (INT i = 0; i < Nodes.Num(); i++)
                AttachProjectorToNode(Level->XLevel->Model, Nodes(i), RenderInfo,
                                      bClipBSP ? FrustumPlanes : NULL);
        }
        if ((bProjectStaticMesh || bProjectActor) && Level->XLevel->Hash) {
            FMemMark Mark(GMem);
            FCheckResult *First = Level->XLevel->Hash->ActorEncroachmentCheck(GMem, this, Location,
                                                                              Rotation, 0x8000, 0);
            for (FCheckResult *Check = First; Check; Check = Check->Next) {
                AActor *Actor = Check->Actor;
                if (Actor->bAcceptsProjectors && (!ProjectTag || Actor->Tag == ProjectTag)) {
                    if (bProjectStaticMesh && Actor->StaticMesh) {
                        if (Actor->bStatic)
                            FStaticMeshProjectorClipper Clipper(Actor, RenderInfo);
                        else
                            Actor->AttachProjector(this);
                    } else if (bProjectActor && Actor->Mesh) {
                        Actor->AttachProjector(this);
                    }
                }
            }
            Mark.Pop();
        }
    }

    if (RenderInfo->ReferenceCount == 1) {
        RenderInfo->RemoveReference();
        RenderInfo = NULL;
    } else if (!bDynamicAttach && !bLevelStatic) {
        XLevel->AttachedProjectors.AddItem(RenderInfo);
    }
}

// The bodies follow the recorded units.

// The link reads the functions below as context. Other sources record them.

// The array's own function, which render/projector_level_types.h does not declare.
class FArrayAdd {
public:
    INT Add(INT Count, INT ElementSize);
};

// TArray<T>::AddItem
template <class T> INT TArray<T>::AddItem(const T &Item)
{
    INT Index = ((FArrayAdd *)this)->Add(1, sizeof(T));
    (*this)(Index) = Item;
    return Index;
}
template INT TArray<FProjectorRenderInfo *>::AddItem(FProjectorRenderInfo *const &Item);

// FStaticMeshProjectorClipper::~FStaticMeshProjectorClipper
__declspec(noinline) FStaticMeshProjectorClipper::~FStaticMeshProjectorClipper() {}
