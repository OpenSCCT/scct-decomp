// versus_geometric_axis_profile.cpp -- where a node of a level's search tree is best split
//
// A profile lists the places along one axis at which the number of elements changes. Names are
// invented.
#include "versus_geometric_builder.h"

// The highest count of any place in the list.
inline INT MostElements(TPointerArray<FSplitPoint> &Points)
{
    INT MostCount = 0;
    INT i = 0;
    if (Points.Num() > 0) {
        FSplitPoint **Items = (FSplitPoint **)Points.Data;
        do {
            if (Items[i]->Count > MostCount)
                MostCount = Items[i]->Count;
            i++;
        } while (i < Points.Num());
    }
    return MostCount;
}

// FAxisProfile::FindBest
// The best place to split is near the middle and crosses few elements.
UBOOL FAxisProfile::FindBest(FLOAT &Score, FLOAT &Position)
{
    INT MostCount = MostElements(Points);
    INT i;
    FLOAT Half = ((&Node->Max.X)[Axis] - (&Node->Min.X)[Axis]) * 0.5f;
    FLOAT Best = 0.f;
    FSplitPoint *BestPoint = 0;
    FLOAT MiddleWeight = Node->Builder->MiddleWeight;
    FLOAT CountWeight = Node->Builder->CountWeight;
    FLOAT Margin = Node->Builder->Margin;
    i = 0;
    if (Points.Num() > 0) {
        FSplitPoint **Items = (FSplitPoint **)Points.Data;
        do {
            FSplitPoint *Point = Items[i];
            FLOAT CountScore = (FLOAT)(MostCount - Point->Count) / (FLOAT)MostCount * CountWeight;
            FLOAT Distance = Point->Position - (Half + (&Node->Min.X)[Axis]);
            Distance = Distance >= 0.f ? Distance : -Distance;
            FLOAT Total = (Half - Distance) / Half * MiddleWeight + CountScore;
            if (Best < Total && Margin + (&Node->Min.X)[Axis] < Point->Position
                && (&Node->Max.X)[Axis] - Margin > Point->Position) {
                Best = Total;
                BestPoint = Point;
            }
            i++;
        } while (i < Points.Num());
    }
    if (BestPoint) {
        Score = Best;
        Position = BestPoint->Position;
        return 1;
    }
    return 0;
}

// FAxisProfile::ThinsAtMin
// Whether the count drops again within the margin of the low end.
UBOOL FAxisProfile::ThinsAtMin()
{
    UBOOL bThins = 0;
    UBOOL bRisen = 0;
    INT MostCount = 0;
    INT i = 0;
    if (Points.Num() > 0) {
        FLOAT Limit = (&Node->Min.X)[Axis] + Node->Builder->Margin;
        FSplitPoint **Items = (FSplitPoint **)Points.Data;
        do {
            FSplitPoint *Point = Items[i];
            if (Point->Position > Limit)
                break;
            if (bRisen && Point->Count < MostCount) {
                bThins = 1;
                break;
            }
            if (Point->Count > MostCount) {
                bRisen = 1;
                MostCount = Point->Count;
            }
            i++;
        } while (i < Points.Num());
    }
    return bThins;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_GeometricAxisProfile(FGeometricBuilder *Builders, FLOAT *Results)
{
    FAxisProfile Profile(Builders[0].Root, 0);
    if (Profile.FindBest(Results[0], Results[1]) && Profile.ThinsAtMin())
        Escape(&Profile);
    FAxisProfile Other(Builders[1].Root, 1);
    if (Other.FindBest(Results[2], Results[3]) && Other.ThinsAtMin())
        Escape(&Other);
    Escape((void *)&GMath_Zero);
    Escape(&GMalloc);
}
