// player_jumps.cpp -- the jumps of AEPlayerController: on the spot, over an obstacle and into the split between walls
#include "player_controller_view.h"
#include "../../actor/volumes.h"
#include "../../core/mem_stack.h"
#include "../../level/check_result.h"
#include "../../actor/actor_to_world_inline.h"

// AEPlayerController::CanSplitJump (0x2ca8e0) -- whether the player stands in a volume for split jumps with two walls at
// the right distance. It keeps the way for the move. The name is invented.
UBOOL AEPlayerControllerView::CanSplitJump()
{
    UBOOL bFound = 0;
    FMemMark Mark(GMem);
    FCheckResult *Link;
    {
        FCollisionHashBase *Hash = XLevel->Hash;
        FVector Extent(1, 1, 1);
        Link = Hash->ActorBoxCheck(GMem, EPawn->Location, Extent);
    }
    for (; Link; Link = Link->Next) {
        if (Link->Actor->bIsVolume && Link->Actor->IsA(APhysicsVolume::StaticClass())
        && ((APhysicsVolume *)Link->Actor)->bSplitJump
        && ((APhysicsVolume *)Link->Actor)->Encompasses(EPawn->Location)) {
            FRotator orientationEnd;
            FVector Front(65.0f, 0.0f, 0.0f);
            FVector Right(40.0f, 40.0f, 0.0f);
            FVector Left(40.0f, -40.0f, 0.0f);
            FVector locationEnd;
            if (FindSplitWalls(orientationEnd, locationEnd, Front)
            || FindSplitWalls(orientationEnd, locationEnd, Right)
            || FindSplitWalls(orientationEnd, locationEnd, Left)) {
                EPawn->m_locationStart = EPawn->Location;
                EPawn->m_locationEnd = EPawn->Location;
                EPawn->m_orientationStart = EPawn->Rotation;
                EPawn->m_orientationEnd = orientationEnd;
                bFound = 1;
            }
            break;
        }
    }
    Mark.Pop();
    return bFound;
}

// AEPlayerController::execTryJump (0x2caca0) -- script native 1187.
void AEPlayerController::execTryJump(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (((AEPlayerControllerView *)this)->CanSkipObstacle()) {
        m_CrStart = EPawn->bIsCrouched;
        GotoState(FName(L"s_PlayerWalking", FNAME_Find));
        if (m_SkipOn) {
            EPawn->bWantsToCrouch = 1;
            EPawn->Crouch(0);
            GotoLabel(FName(L"OnObstacle", FNAME_Find), 0, 0);
        } else {
            if (EPawn->bIsCrouched)
                EPawn->bWantsToCrouch = 0;
            GotoLabel(FName(L"OverObstacle", FNAME_Find), 0, 0);
        }
    } else if (((AEPlayerControllerView *)this)->CanSplitJump()) {
        m_CrStart = EPawn->bIsCrouched;
        EPawn->UnCrouch(0);
        EPawn->bWantsToCrouch = 0;
        GotoState(FName(L"s_Split", FNAME_Find));
        GotoLabel(FName(L"Split", FNAME_Find), 0, 0);
    } else {
        if (EPawn->bIsCrouched) {
            FVector Place = EPawn->Location;
            Place.Z += EPawn->StandHeight - EPawn->CrouchHeight;
            FVector Extent;
            Extent.Y = Extent.X = EPawn->StandRadius;
            Extent.Z = EPawn->StandHeight;
            if (EPawn->FastPointCheck(Place, Extent, 1, 1)) {
                GotoState(FName(L"s_PlayerWalking", FNAME_Find));
                GotoLabel(FName(L"jumpstart", FNAME_Find), 0, 0);
            }
        } else {
            GotoState(FName(L"s_PlayerWalking", FNAME_Find));
            GotoLabel(FName(L"jumpstart", FNAME_Find), 0, 0);
        }
    }
}

// 0x2bd960 IsPushingToward, 95.89, 236/236 bytes: only the order of 'push eax' and two stores differs
//    INT Yaw = Rotation.Yaw;
//    FLOAT MinForce = eGame->m_minForce;
//    if (appSqrt(aForward * aForward + aStrafe * aStrafe) > MinForce) {
//        FVector Push(aForward, aStrafe, 0.0f);
//        FVector Norm = Push.SafeNormal();
//        FRotator Turn;
//        if (Limit < (Direction | ((Turn = Norm.Rotation()) + FRotator(0, Yaw, 0)).Vector()))
//            return 1;
//    }
//    return 0;

// AEPlayerController::FindSplitWalls (0x2bf670) -- looks for two walls that the player can stand between with his legs
// spread. The name is invented.
UBOOL AEPlayerControllerView::FindSplitWalls(FRotator &orientationEnd, FVector &locationEnd,
    const FVector &Offset)
{
    FVector FirstHit, FirstNormal, SecondHit, SecondNormal;
    FVector Start = EPawn->Location;
    if (!EPawn->TraceCheck(FirstHit, FirstNormal, EPawn->ToWorld(Offset), Start, GDefaultVector, 0,
        1, 1, 0, 0))
        return 0;
    if (((FirstHit - Start) | FirstNormal) > 0.0f)
        FirstNormal = -FirstNormal;
    FirstHit.Z += 155.0f;
    FirstNormal.Z = 0.0f;
    FirstNormal = FirstNormal.SafeNormal();
    if (!EPawn->TraceCheck(SecondHit, SecondNormal, FirstHit + FirstNormal * 200.0f,
        FirstHit + FirstNormal * 20.0f,
    GDefaultVector, 0, 1, 1, 0, 0))
    return 0;
    if (((SecondHit - FirstHit) | SecondNormal) > 0.0f)
        SecondNormal = -SecondNormal;
    SecondNormal.Z = 0.0f;
    SecondNormal = SecondNormal.SafeNormal();
    FLOAT Width = (SecondHit - FirstHit).Size2D();
    if ((FirstNormal | SecondNormal) < -0.8f && Width > 126.0f && Width < 194.0f) {
        m_SplitBlend = Clamp((192.0f - Width) / 64.0f, 0.0f, 1.0f);
        orientationEnd = (FirstHit - SecondHit).Rotation();
        FVector Middle = (SecondHit + FirstHit) * 0.5f;
        Middle.Z -= 155.0f;
        Middle.Z += (EPawn->StandHeight - EPawn->CollisionHeight);
        Middle.Z += (300.0f - EPawn->StandHeight);
        locationEnd = FirstHit + FirstNormal * (EPawn->CollisionRadius + 1.0f);
        locationEnd.Z -= 155.0f;
        FVector Extent = EPawn->GetCylinderExtent();
        Extent.Z *= 0.35f;
        if (!EPawn->TraceCheck(SecondHit, SecondNormal, Middle, EPawn->Location, Extent, 0, 1, 0,
            0, 0))
            return 1;
    }
    return 0;
}

// AEPlayerController::IsPushingToward (0x2bd960) -- whether the player pushes the stick into a direction.
UBOOL AEPlayerController::IsPushingToward(const FVector &Direction, FLOAT Limit)
{
    INT Yaw = Rotation.Yaw;
    FLOAT MinForce = eGame->m_minForce;
    if (appSqrt(aForward * aForward + aStrafe * aStrafe) > MinForce) {
        FVector Push(aForward, aStrafe, 0.0f);
        FVector Norm = Push.SafeNormal();
        if ((Direction | (Norm.Rotation() + FRotator(0, Yaw, 0)).Vector()) > Limit)
            return 1;
    }
    return 0;
}
