// UESBPatch slot 48 (RVA 0x9ca30): adds an impulse, scaled by the inverse of
// the patch mass, to one particle's velocity. Field names are neutral guesses.
#include "../math/core_math.h"
#include "soft_body_records.h"


class UESBPatch
{
public:
    virtual void AddImpulse(int Index, const FVector &Impulse);
    char unk_4[0x6c];
    FESBParticle *Particles;   // 0x70
    char unk_74[0x130 - 0x74];
    float Mass;                // 0x130
};

void UESBPatch::AddImpulse(int Index, const FVector &Impulse)
{
    FVector Delta = Impulse / Mass;
    Particles[Index].Force += Delta;
}
