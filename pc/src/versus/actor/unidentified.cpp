// unidentified.cpp

#include "../particles/emitter.h"

class UMaterial;

// AActor::GetSkin
UMaterial *AActor::GetSkin(INT Index)
{
    if ( Index < Skins.Num() )
    {
        return Skins(Index);
    }
    return 0;
}

// AEmitter::MarkEmittersForDeletion
void AEmitter::MarkEmittersForDeletion()
{
    DeleteParticleEmitters = 1;
}
