// pawn_climbables.cpp -- the climbable geometry within reach of a pawn's hands
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "pawn_modes_layout.h"

extern "C" void *__cdecl _alloca(unsigned int Size);
#define appAlloca(Size) ((Size) == 0 ? 0 : _alloca(((Size) + 7) & ~7))

// ASBasePawn::FindClimbables: the element the pawn holds and the nearest one it can go on to.
// Name invented.
void ASBasePawn::FindClimbables(FGeometricElement *&Current, FGeometricElement *&Next)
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

// Scaffolding for the link, not part of the unit.
void Driver_FindClimbables(ASBasePawn *Pawn, FGeometricElement **Current, FGeometricElement **Next)
{
    Pawn->FindClimbables(*Current, *Next);
    Pawn->FindClimbables(*Next, *Current);
}
