// esb_chain_build.cpp -- building the soft body chain of an ESBChainActor
#include "esb_classes.h"

// AESBChainActor::Build: with BUILD a vertical row of particles, each linked to the next one
void AESBChainActor::Build(const TCHAR *Cmd)
{
    if (ParseCommand(&Cmd, L"BUILD")) {
        FLOAT HalfLength = 0.5f * (nbSeg * Length);
        SoftBody = new (XLevel) UESBChain(this);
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
        Box.Init();
        Box += Low;
        Box += High;
        SoftBody->Bounds = Box;
        SoftBody->SetSize(nbU, nbV);
        SoftBody->Update(0.f);
    } else {
        SoftBody->ExecCommand(Cmd, 0);
    }
}
