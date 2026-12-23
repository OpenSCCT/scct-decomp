// esb_patch_build.cpp -- building the soft body cloth of an ESBPatchActor
#include "esb_classes.h"

// AESBPatchActor::Build: with BUILD a grid of nbU by nbV cells that hangs in the XZ plane. Its
// corners and edges are fixed where the flags of the actor say so.
void AESBPatchActor::Build(const TCHAR *Cmd)
{
    if (ParseCommand(&Cmd, L"BUILD")) {
        SoftBody = new (XLevel) UESBPatch(this);
        FLOAT HalfU = nbU * ULength * 0.5f;
        FLOAT HalfV = nbV * VLength * 0.5f;

        INT u, v;
        for (v = 0; v <= nbV; v++)
            for (u = 0; u <= nbU; u++) {
                FLOAT Row = -v;                 // the rows go down from the top one
                UBOOL bFixed;
                if (FixedTopLeft && u == 0 && v == 0)
                    bFixed = 1;
                else if (FixedTopRight && u == nbU && v == 0)
                    bFixed = 1;
                else if (FixedBottomLeft && u == 0 && v == nbV)
                    bFixed = 1;
                else if (FixedBottomRight && u == nbU && v == nbV)
                    bFixed = 1;
                else if (FixedTop && v == 0)
                    bFixed = 1;
                else if (FixedBottom && v == nbV)
                    bFixed = 1;
                else if (FixedLeft && u == 0)
                    bFixed = 1;
                else if (FixedRight && u == nbU)
                    bFixed = 1;
                else
                    bFixed = 0;
                SoftBody->AddParticle(bFixed,
                                      FVector(u * ULength - HalfU, 0.f, Row * VLength + HalfV),
                                      (FLOAT)u / nbU, (FLOAT)v / nbV);
            }

        // Two fixed particles need no link.
        for (v = 0; v <= nbV; v++)
            for (u = 0; u <= nbU; u++) {
                INT Index = v * (nbU + 1) + u;
                if (u != nbU && (!SoftBody->Particles(Index).bFixed
                                 || !SoftBody->Particles(Index + 1).bFixed))
                    SoftBody->AddLink(Index, Index + 1, ULength);
                if (v != nbV && (!SoftBody->Particles(Index).bFixed
                                 || !SoftBody->Particles(Index + nbU + 1).bFixed))
                    SoftBody->AddLink(Index, Index + nbU + 1, VLength);
            }

        FVector Low(-HalfU, 0.f, -HalfV);
        FVector High(HalfU, 0.f, HalfV);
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
