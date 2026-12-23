// pawn_pipe_climb_events_link.cpp -- script events and the element search of a pawn on a
// pipe, linked in as context
//
// Each body follows the recorded unit of that event (actor/actor_events_check_owner_updated.cpp,
// script/event_parameter_thunks.cpp and game/pawn/pawn_events.cpp), which declare their
// own classes. Never a unit.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_CROSS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_NEGATE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SCALE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SIZE_SQUARED_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_TIMES_CALLED   // retail calls the copy out of line
#include "pawn_pipe_climb_layout.h"

// 0x927b0
FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : FIteratorActorList(InNext, 0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), bNonBlocking(0)
{
}

struct AController_eventNotifyHitWall_Parms {
    FVector HitNormal;
    AActor *Wall;
    UBOOL   ReturnValue;
};

UBOOL AController::eventNotifyHitWall(FVector HitNormal, AActor *Wall)
{
    AController_eventNotifyHitWall_Parms Parms;
    Parms.ReturnValue = 0;
    if (IsProbing(NAME_NotifyHitWall)) {
        Parms.HitNormal = HitNormal;
        Parms.Wall = Wall;
        ProcessEvent(FindFunctionChecked(NAME_NotifyHitWall, 0), &Parms, 0);
    }
    return Parms.ReturnValue;
}

struct ASPlayerController_eventZipLine_Parms {
    FVector  Position;
    FRotator Facing;
};

void ASPlayerController::eventZipLine(FVector Position, FRotator Facing)
{
    ASPlayerController_eventZipLine_Parms Parms;
    Parms.Position = Position;
    Parms.Facing = Facing;
    ProcessEvent(FindFunctionChecked(NAME_ZipLine, 0), &Parms, 0);
}

struct ASPlayerController_eventPipe_Parms {
    FVector  Position;
    FRotator Facing;
};

void ASPlayerController::eventPipe(FVector Position, FRotator Facing)
{
    ASPlayerController_eventPipe_Parms Parms;
    Parms.Position = Position;
    Parms.Facing = Facing;
    ProcessEvent(FindFunctionChecked(NAME_Pipe, 0), &Parms, 0);
}

struct ASPlayerController_eventOrthoPipeH_Parms {
    UBOOL bReverse;
};

void ASPlayerController::eventOrthoPipeH(UBOOL bReverse)
{
    ASPlayerController_eventOrthoPipeH_Parms Parms;
    Parms.bReverse = bReverse;
    ProcessEvent(FindFunctionChecked(NAME_OrthoPipeH, 0), &Parms, 0);
}

extern "C" void *__cdecl _alloca(unsigned int Size);
#define appAlloca(Size) ((Size) == 0 ? 0 : _alloca(((Size) + 7) & ~7))

// The element the pawn holds and the nearest one it can go on to. The body is that of the recorded
// unit in game/pawn/pawn_climbables.cpp. Name invented.
void ASBasePawn::FindClimbables(FGeometricElement *&Current,
                                                     FGeometricElement *&Next)
{
    if (m_CurrentArmsRadius == 0.f)
        return;

    FVector Zone = m_CurrentArmsZone;
    FCoords Coords = ToWorld();
    FVector Center = Zone.TransformPointBy(Coords);
    FLOAT Radius = m_CurrentArmsRadius;
    FLOAT Best = Radius;
    FLOAT BestNext = Radius;
    FVector Max(Center.X + Radius, Center.Y + Radius, Center.Z + Radius);
    FVector Min(Center.X - Radius, Center.Y - Radius, Center.Z - Radius);
    TArray<FGeometricElement *> &Elements = GetLevel()->GetElements(Min, Max, 500.f);
    if (Elements.Num() <= 0)
        return;

    FLOAT *Distances = (FLOAT *)appAlloca(Elements.Num() * sizeof(FLOAT));
    INT i;
    switch (Physics) {
    default:
        for (i = 0; i < Elements.Num(); i++)
            Distances[i] = Elements(i)->Distance(Center);
        break;
    case PHYS_OnPipeH:
        for (i = 0; i < Elements.Num(); i++) {
            FGeometricElement *Element = Elements(i);
            Distances[i] = Element->Distance(Center);
            if (Element->GetKind() == GEO_PipeH && Distances[i] < Best) {
                Best = Distances[i];
                Current = Element;
            }
        }
        break;
    case PHYS_OnPipe:
        for (i = 0; i < Elements.Num(); i++) {
            FGeometricElement *Element = Elements(i);
            Distances[i] = Element->Distance(Center);
            if (Element->GetKind() == GEO_Pipe && Distances[i] < Best) {
                Best = Distances[i];
                Current = Element;
            }
        }
        break;
    }

    if (!Current) {
        for (i = 0; i < Elements.Num(); i++) {
            if (Distances[i] < Best) {
                Best = Distances[i];
                Current = Elements(i);
            }
        }
        if (!Current)
            return;
    }

    for (i = 0; i < Elements.Num(); i++) {
        FGeometricElement *Element = Elements(i);
        INT Kind = Element->GetKind();
        if (Element == Current)
            continue;
        if (Current->GetKind() == GEO_Pipe
            && (Kind == GEO_PipeH || Kind == GEO_Fence || Kind == GEO_Ledge)
            && Distances[i] < BestNext) {
            BestNext = Distances[i];
            Next = Element;
        } else if (Current->GetKind() == GEO_PipeH && (Kind == GEO_Fence || Kind == GEO_Pipe)
                   && Distances[i] < Radius) {
            Next = Element;
            return;
        } else if (Current->GetKind() == GEO_Ledge && Kind == GEO_Pipe && Distances[i] < Radius) {
            Next = Element;
            return;
        } else if (Current->GetKind() == Kind && Distances[i] < BestNext) {
            if (Current->Touches(Element)) {
                BestNext = Distances[i];
                Next = Element;
            } else if (Current->GetKind() == GEO_Pipe && Kind == GEO_Pipe) {
                BestNext = Distances[i];
                Next = Element;
            }
        }
    }
}
