// actor_projectors.cpp -- AActor: the projectors that throw a picture on it
#include "../core/containers.h"
#include "../render/projector_info.h"
#include "actor_projectors.h"
#include "projector.h"

// AActor::DetachProjector: takes a projector off the list. The last list that held its data deletes them.
void AActorProjectors::DetachProjector(AProjector *Projector)
{
    Projectors.RemoveItem(Projector->RenderInfo);
    ((UProjectorRenderReferences *)Projector->RenderInfo)->RemoveReference();
}

// AActor::AttachProjector: puts a projector on the list. The name is that of Versus.
void AActorProjectors::AttachProjector(AProjector *Projector)
{
    Projectors.AddUniqueItem(((UProjectorRenderReferences *)Projector->RenderInfo)->AddReference());
}
