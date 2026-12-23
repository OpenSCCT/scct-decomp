// esb_strip_door_build.cpp -- building the soft body of an ESBStripDoorActor
#include "esb_bodies.h"

// AESBStripDoorActor::Build: with BUILD nbU strips that hang side by side, each a ring of particles
// that goes down one edge and up the other
void AESBStripDoorActor::Build(const TCHAR *Cmd)
{
    if (ParseCommand(&Cmd, L"BUILD")) {
        FLOAT HalfU = 0.5f * (nbU * ULength);
        FLOAT HalfV = 0.5f * (nbV * VLength);
        SoftBody = new (XLevel) UESBStripDoor(this);

        INT StripSize = nbV * 2 + 2;
        for (INT Strip = 0; Strip < nbU; Strip++) {
            INT Base = Strip * StripSize;
            FLOAT LeftU = appFrand();
            FLOAT RightU = ULength / (nbU * ULength) + LeftU;

            // Down the left edge from the fixed particle at the top
            SoftBody->AddParticle(1, FVector(Strip * ULength - HalfU, 0.f, HalfV), LeftU, 0.f);
            for (INT v = 1; v <= nbV; v++) {
                FLOAT Row = -v;
                SoftBody->AddParticle(0, FVector(Strip * ULength - HalfU, 0.f,
                                                 Row * VLength + HalfV),
                                      LeftU, v * VLength / (nbV * VLength));
            }

            // Up the right edge
            for (INT w = nbV; w >= 1; w--) {
                FLOAT Row = -w;
                SoftBody->AddParticle(0, FVector((Strip + 1) * ULength - HalfU, 0.f,
                                                 Row * VLength + HalfV),
                                      RightU, w * VLength / (nbV * VLength));
            }
            FLOAT Right = (Strip + 1) * ULength;
            SoftBody->AddParticle(1, FVector(Right - HalfU, 0.f, HalfV), RightU, 0.f);

            // Link the particles down both edges, then across.
            for (INT i = 0; i < nbV; i++) {
                INT Opposite = (nbV - i) * 2 + 1;
                SoftBody->AddLink(Base + i, Base + i + 1, VLength);
                SoftBody->AddLink(Base + Opposite + i, Base + Opposite + i - 1, VLength);
            }
            for (INT j = 1; j <= nbV; j++)
                SoftBody->AddLink(Base + j, nbV * 2 - j + Base + 1, ULength);
        }

        FVector Low(-HalfU, 0.f, -HalfV);
        FVector High(HalfU, 0.f, HalfV);
        FBox Box;
        Box.Init();
        Box += Low;
        Box += High;
        SoftBody->Bounds = Box;
        SoftBody->SetSize(nbU, nbV);
        SoftBody->VirtualSlot36(0);
    } else {
        SoftBody->ExecCommand(Cmd, 0);
    }
}
