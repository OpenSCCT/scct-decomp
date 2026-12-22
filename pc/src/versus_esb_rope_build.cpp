// versus_esb_rope_build.cpp -- building the soft body rope of an ESBRopeActor
#include "versus_esb_bodies.h"

// UESBRope::UESBRope
UESBRope::UESBRope(AActor *InOwner) : UESoftBody(InOwner)
{
    unk_15c = INDEX_NONE;
    unk_160 = INDEX_NONE;
    NumIterations = 1;
    NumNormalizeIterations = 8;
}

// AESBRopeActor::Build: with BUILD a vertical row of particles, each linked to the next one
void AESBRopeActor::Build(const TCHAR *Cmd)
{
    if (ParseCommand(&Cmd, L"BUILD")) {
        FLOAT HalfLength = 0.5f * (nbSeg * Length);
        SoftBody = new (XLevel) UESBRope(this);
        SoftBody->InitFromOwner();

        // The top end is fixed. Row counts down: the particles hang below the first one.
        SoftBody->AddParticle(1, FVector(0.f, 0.f, HalfLength), 0.f, 0.f);
        INT i;
        INT Row = 0;
        for (i = 1; i <= nbSeg; i++, Row--)
            SoftBody->AddParticle(0, FVector(0.f, 0.f, (Row - 1) * Length + HalfLength), 0.f,
                                  (FLOAT)i / nbSeg);
        for (i = 0; i < nbSeg; i++)
            SoftBody->AddLink(i, i + 1, Length);

        FVector Low(0.f, 0.f, -HalfLength);
        FVector High(0.f, 0.f, HalfLength);
        FBox Box;
        Box += Low;
        Box += High;
        SoftBody->Bounds = Box;
        SoftBody->SetSize(nbU, nbV);
        SoftBody->VirtualSlot36(0);
    } else {
        SoftBody->ExecCommand(Cmd, 0);
    }
}
