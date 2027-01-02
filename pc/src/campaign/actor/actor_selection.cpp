// actor_selection.cpp -- AActor and ALight: lists of what belongs to them
#include "../level/level.h"
#include "../mesh/static_mesh.h"
#include "light_views.h"

// AActor::SelectLinked: adds the actors that have the tag to which this one is attached. The name comes from the C++
// block of the package.
void AActor::SelectLinked(TArray<AActor *> &LinkedActors)
{
    if (AttachTag != NAME_None) {
        for (INT i = 0; i < XLevel->Actors.Num(); i++) {
            AActor *Actor = XLevel->Actors(i);
            if (Actor->Tag == AttachTag)
                LinkedActors.AddUniqueItem(Actor);
        }
    }
}

// ALight::CollectStaticMeshes: adds the mesh of the cone of a spot light. The name comes from the C++ block of the
// package.
UBOOL ALightView::CollectStaticMeshes(TArray<UStaticMesh *> &smeshes, const FZoneBits *_zonebits)
{
    if (AActor::CollectStaticMeshes(smeshes, _zonebits)) {
        if (SpotVolume && SpotVolume->unk_1d0) {
            UStaticMesh *Used = SpotVolume;
            smeshes.AddUniqueItem(Used);
        }
        return 1;
    }
    return 0;
}
