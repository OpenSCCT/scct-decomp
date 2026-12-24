// sprite_emitter_life.cpp -- an emitter of flat particles that face the eye: setting up and moving
#include "../math/app_math.h"
#include "../materials/material.h"
#include "particle_emitter.h"

// USpriteEmitter::PostEditChange: a property was changed in the editor.
void USpriteEmitter::PostEditChange()
{
    UParticleEmitter::PostEditChange();
    CleanUp();
    Initialize(MaxParticles);
}

// USpriteEmitter::IsSelfLit: whether the material shines by itself
bool USpriteEmitter::VirtualSlot35()
{
    return Material && Material->IsSelfLit();
}

// USpriteEmitter::UpdateParticles: moves the particles and grows the box around them by the largest one.
INT USpriteEmitter::UpdateParticles(FLOAT DeltaTime)
{
    INT ActiveCount = UParticleEmitter::UpdateParticles(DeltaTime);
    FLOAT Size = MaxSizeScale;
    if (UniformSize)
        Size *= Max(StartSizeRange.X.Min, StartSizeRange.X.Max);
    else
        Size *= Max(Max(StartSizeRange.X.Min, StartSizeRange.X.Max), Max(StartSizeRange.Y.Min, StartSizeRange.Y.Max));
    BoundingBox = BoundingBox.ExpandBy(Size);
    return ActiveCount;
}
