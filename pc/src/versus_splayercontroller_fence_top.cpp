// versus_splayercontroller_fence_top.cpp -- lets a climbing pawn go over the top of a fence
#include "versus_pawn_physics_layout.h"

// How far above the pawn and below the fence top there has to be room. Names invented.
extern const FLOAT GFenceTopRise;
extern const FLOAT GFenceTopDrop;

// The angles as the network sends them, without their two low bits. Name invented.
inline FRotator RoundTurn(const FRotator &R)
{
    return FRotator(R.Pitch & 0xfffc, R.Yaw & 0xfffc, R.Roll & 0xfffc);
}

// Whether the fence ends within reach of the pawn's hands with room above and behind it. It then
// tells the script to climb over. Name invented, the event it sends is FenceTop. The
// receiver is a player controller: it reads that class's SBPawn.
UBOOL AController::TryFenceTop(FGeometricElement *Fence, const FVector &Arms,
                               FGeometricElement *Next, FLOAT Radius)
{
    ASPlayerController *Player = (ASPlayerController *)this;
    FVector Nearest;
    FVector Normal;
    FVector First;
    FVector Second;
    Fence->FindNearest(Nearest, Normal, Arms);
    Fence->GetEnds(First, Second);
    FVector Facing = Pawn->Rotation.Vector();
    Facing = Facing.SafeNormal();
    FLOAT Along = Normal.X;
    Normal.X = Normal.Y;
    Normal.Y = -Along;
    if ((Facing | Normal) > 0.f)
        Normal = -Normal;
    FRotator Turn = RoundTurn((-Normal).Rotation());
    FVector Top = Nearest + Normal * Player->SBPawn->m_FenceArmsZone.X;
    Top.Z -= Player->SBPawn->m_FenceArmsZone.Z;
    if (Arms.Z > Nearest.Z) {
        FCheckResult Hit(1.f);
        FVector Start = Pawn->Location;
        FVector End = Start;
        End.Z += GFenceTopRise;
        FVector Extent(35.f, 35.f, 20.f);
        GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, 0x2df, Extent);
        if (Hit.Time == 1.f) {
            Start = End - Normal * 75.f;
            GetLevel()->SingleLineCheck(Hit, Pawn, Start, End, 0x2df, Extent);
            if (Hit.Time == 1.f) {
                End = Start;
                End.Z -= GFenceTopDrop;
                GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, 0x2df, Extent);
                if (Hit.Time == 1.f) {
                    eventFenceTop(Top, Turn);
                    return 1;
                }
            }
        }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_TryFenceTop(AController *Player, FGeometricElement *Fence, const FVector &Arms)
{
    if (Player->TryFenceTop(Fence, Arms, 0, 1.f))
        Player->TryFenceTop(Fence, Arms, Fence, 2.f);
}
