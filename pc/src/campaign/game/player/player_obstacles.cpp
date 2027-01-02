// player_obstacles.cpp -- how AEPlayerController finds a low obstacle that the player can jump over or climb on
#include "player_controller_view.h"
#include "../../actor/actor_to_world_inline.h"
#include "../../math/vector_add.h"

// AEPlayerController::CanSkipObstacle (0x2c0880) -- looks for a low edge in front of the player and decides whether he
// goes over it or on it. It keeps the way and the animations for the move. The name is invented.
UBOOL AEPlayerControllerView::CanSkipObstacle()
{
    FVector Front = EPawn->Rotation.Vector();
    FVector Extent(EPawn->StandRadius, EPawn->StandRadius, EPawn->StandHeight);
    FVector HalfExtent(Extent.X, Extent.Y, Extent.Z * 0.5f);
    FVector Start = EPawn->Location;
    Start.Z += (EPawn->StandHeight - EPawn->CollisionHeight);
    FVector Box = Extent;
    Box *= 0.5f;
    FVector Center = Start;
    AddVector(Center, Front * EPawn->CollisionRadius);
    FLOAT BestDistance = 1000.0f;
    UBOOL bFound = 0;
    FGeoElement *Best = 0;

    static FName OverLow(L"SkipStOvLo0", FNAME_Intrinsic);
    static FName OverMedium(L"SkipStOvMd0", FNAME_Intrinsic);
    static FName OverHigh(L"SkipStOvHi0", FNAME_Intrinsic);
    static FName OnLow(L"SkipStOnLo0", FNAME_Intrinsic);
    static FName OnMedium(L"SkipStOnMd0", FNAME_Intrinsic);
    static FName OnHigh(L"SkipStOnHi0", FNAME_Intrinsic);

    TArray<FGeoElement *> &Elements = *(TArray<FGeoElement *> *)XLevel->VirtualSlot47(Center - Box,
        Center + Box);
    for (INT i = 0; i < Elements.Num(); i++) {
        if (!Elements(i)->IsDisabled()) {
            FLOAT Distance = Elements(i)->DistanceTo(Center);
            if (Distance < BestDistance && Elements(i)->GetType() == 8) {
                BestDistance = Distance;
                Best = Elements(i);
            }
        }
    }

    if (Best) {
        FVector Point(0, 0, 0);
        FVector Direction(0, 0, 0);
        Best->FindNearestPoint(Point, Direction, Start);
        if ((Start - Point).Size2D() < EPawn->CollisionRadius + 26.0f) {
            FLOAT OldX = Direction.X;
            Direction.X = Direction.Y;
            Direction.Y = -OldX;
            FLOAT Facing = Front | Direction;
            if (Facing < 0.0f) {
                Direction = -Direction;
                Facing = -Facing;
            }
            FVector Edge = Point + Direction * -(EPawn->CollisionRadius + 1.0f);
            Edge.Z = Start.Z;
            FLOAT Height = Point.Z - (Start.Z - Extent.Z);
            if (Height > 20.0f && Height < 114.0f && Facing > 0.5f) {
                FVector HitLocation, HitNormal;
                FVector LowStart = Edge;
                FVector LowEnd = Edge + Direction * (EPawn->CollisionRadius * 2.0f + 14.0f);
                FVector Landing = LowEnd;
                FVector Above = Landing + FVector(0.0f, 0.0f, Height + 20.0f);
                FLOAT Up = ((Height + 1.0f) - (EPawn->StandHeight - EPawn->CrouchHeight));
                LowStart.Z += Up;
                FVector HighStart = LowStart;
                LowEnd.Z += Up;
                FVector HighEnd = LowEnd;
                HighStart.Z += 30.0f;
                HighEnd.Z += 30.0f;
                if (!EPawn->TraceCheck(HitLocation, HitNormal, Edge, Start, Extent, 0, 1, 0, 0, 0)
                && !EPawn->TraceCheck(HitLocation, HitNormal, LowEnd, LowStart, HalfExtent, 0, 1,
                    0, 0, 0)
                && !EPawn->TraceCheck(HitLocation, HitNormal, HighEnd, HighStart, HalfExtent, 0, 1,
                    0, 0, 0)) {
                    if (EPawn->FastPointCheck(Landing, Extent, 1, 0)) {
                        m_SkipHasFloor = EPawn->TraceCheck(HitLocation, HitNormal,
                            Landing - FVector(0.0f, 0.0f, 10.0f), Landing, Extent, 0, 1, 1, 0,
                            0) != 0;
                        EPawn->m_locationStart = EPawn->Location;
                        EPawn->m_locationEnd = Edge;
                        EPawn->m_orientationStart = EPawn->Rotation;
                        EPawn->m_orientationEnd = Direction.Rotation();
                        if (Height < 49.0f) {
                            m_HoistSt = OverLow;
                            m_HoistStB = NAME_None;
                            m_HoistingBlend = 0.0f;
                        } else if (Height < 81.0f) {
                            m_HoistSt = OverMedium;
                            m_HoistStB = OverLow;
                            m_HoistingBlend = Clamp((81.0f - Height) / 32.0f, 0.0f, 1.0f);
                        } else {
                            m_HoistSt = OverHigh;
                            m_HoistStB = OverMedium;
                            m_HoistingBlend = Clamp((113.0f - Height) / 32.0f, 0.0f, 1.0f);
                        }
                        m_SkipOn = 0;
                        bFound = 1;
                    } else {
                        if (EPawn->TraceCheck(HitLocation, HitNormal, Above - FVector(0.0f, 0.0f,
                            22.0f), Above, Extent, 0, 1, 1, 0, 0)) {
                            EPawn->m_locationStart = EPawn->Location;
                            EPawn->m_locationEnd = Edge;
                            EPawn->m_locationStart.Z -= EPawn->CollisionHeight - EPawn->CrouchHeight;
                            EPawn->m_locationEnd.Z -= EPawn->StandHeight - EPawn->CrouchHeight;
                            EPawn->m_orientationStart = EPawn->Rotation;
                            EPawn->m_orientationEnd = Direction.Rotation();
                            if (Height < 49.0f) {
                                m_HoistSt = OnLow;
                                m_HoistStB = NAME_None;
                                m_HoistingBlend = 0.0f;
                            } else if (Height < 81.0f) {
                                m_HoistSt = OnMedium;
                                m_HoistStB = OnLow;
                                m_HoistingBlend = Clamp((81.0f - Height) / 32.0f, 0.0f, 1.0f);
                            } else {
                                m_HoistSt = OnHigh;
                                m_HoistStB = OnMedium;
                                m_HoistingBlend = Clamp((113.0f - Height) / 32.0f, 0.0f, 1.0f);
                            }
                            m_SkipOn = 1;
                            bFound = 1;
                        }
                    }
                }
            }
        }
    }
    return bFound;
}
