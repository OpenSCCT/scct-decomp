// edge_shapes.cpp -- the edges of a level that a pawn can climb, walk or slide along
//
// An edge has two or three places. The class names of the kinds are the tags of their allocations. All other names
// are invented.
#include "edge_shapes.h"
#include "../level/polygon.h"

// How near the places of two edges lie when the edges are the same.
#define SAME_EDGE_DISTANCE 0.1f

// How much wider the box of an edge is than the edge.
#define EDGE_BOX_MARGIN 0.1f

// Cuts a line off at the sides of a box. The name is invented. 0x1e0640
INT ClipLineToBox(FVector &OutStart, FVector &OutEnd, const FVector &Min, const FVector &Max, const FVector &Start,
                  const FVector &End);
// How far a place is from a line, and the nearest place on it. The name is invented. 0x3fa8a0
FLOAT PointToSegmentDistance(FVector &Closest, const FVector &Point, const FVector &Start, const FVector &End);
FLOAT PointToLineDistance(const FVector &Point, FVector &Start, FVector &End);      // 0x3f9740

inline FArchive &operator<<(FArchive &Ar, FVector &V) { return Ar << V.X << V.Y << V.Z; }

// GEdge::Touches -- an edge of any other kind touches none
UBOOL GEdge::Touches(GEdge *Other)
{
    return 0;
}

// GEdge::HasFlag10 -- the bit 0x10 of the flags, whose meaning is not known
UBOOL GEdge::HasFlag10()
{
    return Flags & 0x10;
}

// GEdge::HasFlag20 -- the bit 0x20 of the flags, whose meaning is not known
UBOOL GEdge::HasFlag20()
{
    return Flags & 0x20;
}

// GEdge::GetPoints -- an edge of any other kind has no places
void GEdge::GetPoints(FVector *&First, FVector *&Second, FVector *&Third)
{
    First = 0;
    Second = 0;
    Third = 0;
}

// GEPole::GetType -- the number of this kind of edge
INT GEPole::GetType()
{
    return EDGE_Pole;
}

// GEPipe::GetType -- the number of this kind of edge
INT GEPipe::GetType()
{
    return EDGE_Pipe;
}

// GEPipe::GetPoints -- where its three places are kept
void GEPipe::GetPoints(FVector *&First, FVector *&Second, FVector *&Third)
{
    First = &Start;
    Second = &End;
    Third = &Side;
}

// GENarrowGap::GetType -- the number of this kind of edge
INT GENarrowGap::GetType()
{
    return EDGE_NarrowGap;
}

// GENarrowGap::GetPoints -- where its three places are kept
void GENarrowGap::GetPoints(FVector *&First, FVector *&Second, FVector *&Third)
{
    First = &Start;
    Second = &End;
    Third = &Side;
}

// GENarrowLadder::GetPoints -- where its three places are kept
void GENarrowLadder::GetPoints(FVector *&First, FVector *&Second, FVector *&Third)
{
    First = &Start;
    Second = &End;
    Third = &Side;
}

// GENarrowLadder::GetDistance -- how far a place is from the line through both ends
FLOAT GENarrowLadder::GetDistance(const FVector &Location)
{
    return PointToLineDistance(Location, Start, End);
}

// GENarrowLadder::GetType -- the number of this kind of edge
INT GENarrowLadder::GetType()
{
    return EDGE_NarrowLadder;
}

// GENarrowLadder::GetMemorySize -- the size of the object
INT GENarrowLadder::GetMemorySize()
{
    return sizeof(*this);
}

// GENarrowLadder::GetEnds -- the lower and the upper end
void GENarrowLadder::GetEnds(FVector &First, FVector &Second)
{
    First = Start;
    Second = End;
}

// GELedgeGrab::GetPoints -- where its two places are kept
void GELedgeGrab::GetPoints(FVector *&First, FVector *&Second, FVector *&Third)
{
    First = &Start;
    Second = &End;
    Third = 0;
}

// GELedgeGrab::GetDistance -- how far a place is from the line through both ends
FLOAT GELedgeGrab::GetDistance(const FVector &Location)
{
    return PointToLineDistance(Location, Start, End);
}

// GELedgeGrab::GetType -- the number of this kind of edge
INT GELedgeGrab::GetType()
{
    return EDGE_LedgeGrab;
}

// GELedgeGrab::GetMemorySize -- the size of the object
INT GELedgeGrab::GetMemorySize()
{
    return sizeof(*this);
}

// GELedgeGrab::GetEnds -- both ends
void GELedgeGrab::GetEnds(FVector &First, FVector &Second)
{
    First = Start;
    Second = End;
}

// GEHandOverHand::GetType -- the number of this kind of edge
INT GEHandOverHand::GetType()
{
    return EDGE_HandOverHand;
}

// GERapel::GetType -- the number of this kind of edge
INT GERapel::GetType()
{
    return EDGE_Rapel;
}

// GEPoutre::GetType -- the number of this kind of edge
INT GEPoutre::GetType()
{
    return EDGE_Poutre;
}

// GEFence::GetType -- the number of this kind of edge
INT GEFence::GetType()
{
    return EDGE_Fence;
}

// GEZipLine::GetType -- the number of this kind of edge
INT GEZipLine::GetType()
{
    return EDGE_ZipLine;
}

// GEdge::Serialize -- reads or writes the flags and the tag
void GEdge::Serialize(FArchive &Ar)
{
    Ar << Flags;
    if (Ar.GetPackageVer() >= 62) {
        Ar << Tag;
    } else {
        Tag = NAME_None;
    }
}

// GEPole::FindClosest -- the nearest place on the pole, and upwards
void GEPole::FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point)
{
    PointToSegmentDistance(OutPoint, Point, Start, End);
    OutNormal = FVector(0.0f, 0.0f, 1.0f);
}

// GENarrowLadder::GetBounds -- the box around both ends
void GENarrowLadder::GetBounds(FVector &OutMin, FVector &OutMax)
{
    OutMin.X = Min(Start.X, End.X);
    OutMin.Y = Min(Start.Y, End.Y);
    OutMin.Z = Min(Start.Z, End.Z);
    OutMax.X = Max(Start.X, End.X);
    OutMax.Y = Max(Start.Y, End.Y);
    OutMax.Z = Max(Start.Z, End.Z);
}

// GENarrowLadder::Intersect -- the box around the part of the ladder that lies in a box
UBOOL GENarrowLadder::Intersect(FVector &OutMin, FVector &OutMax, const FVector &BoxMin, const FVector &BoxMax)
{
    FVector First, Second;
    if (!ClipLineToBox(First, Second, BoxMin, BoxMax, Start, End)) {
        return 0;
    }
    OutMin.X = Min(First.X, Second.X);
    OutMin.Y = Min(First.Y, Second.Y);
    OutMin.Z = Min(First.Z, Second.Z);
    OutMax.X = Max(First.X, Second.X);
    OutMax.Y = Max(First.Y, Second.Y);
    OutMax.Z = Max(First.Z, Second.Z);
    return 1;
}

// GENarrowLadder::Serialize -- reads or writes the edge and its three places
void GENarrowLadder::Serialize(FArchive &Ar)
{
    GEdge::Serialize(Ar);
    Ar << Start;
    Ar << End;
    Ar << Side;
}

// GENarrowLadder::FindClosest -- the nearest place on the ladder, and the way to its side
void GENarrowLadder::FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point)
{
    PointToSegmentDistance(OutPoint, Point, Start, End);
    OutNormal = Side - Start;
    OutNormal.Normalize();
}

// GELedgeGrab::GetBounds -- the box around both ends
void GELedgeGrab::GetBounds(FVector &OutMin, FVector &OutMax)
{
    OutMin.X = Min(Start.X, End.X);
    OutMin.Y = Min(Start.Y, End.Y);
    OutMin.Z = Min(Start.Z, End.Z);
    OutMax.X = Max(Start.X, End.X);
    OutMax.Y = Max(Start.Y, End.Y);
    OutMax.Z = Max(Start.Z, End.Z);
}

// GELedgeGrab::Intersect -- the box around the part of the edge that lies in a box, a little wider
UBOOL GELedgeGrab::Intersect(FVector &OutMin, FVector &OutMax, const FVector &BoxMin, const FVector &BoxMax)
{
    FVector First, Second;
    if (!ClipLineToBox(First, Second, BoxMin, BoxMax, Start, End)) {
        return 0;
    }
    OutMin.X = Min(First.X, Second.X) - EDGE_BOX_MARGIN;
    OutMin.Y = Min(First.Y, Second.Y) - EDGE_BOX_MARGIN;
    OutMin.Z = Min(First.Z, Second.Z) - EDGE_BOX_MARGIN;
    OutMax.X = Max(First.X, Second.X) + EDGE_BOX_MARGIN;
    OutMax.Y = Max(First.Y, Second.Y) + EDGE_BOX_MARGIN;
    OutMax.Z = Max(First.Z, Second.Z) + EDGE_BOX_MARGIN;
    return 1;
}

// GELedgeGrab::Serialize -- reads or writes the edge and its two places
void GELedgeGrab::Serialize(FArchive &Ar)
{
    GEdge::Serialize(Ar);
    Ar << Start;
    Ar << End;
}

// GELedgeGrab::FindClosest -- the nearest place on the edge, and its level direction
void GELedgeGrab::FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point)
{
    PointToSegmentDistance(OutPoint, Point, Start, End);
    OutNormal = Start - End;
    OutNormal.Z = 0.0f;
    OutNormal.Normalize();
}

// GEPoutre::FindClosest -- the nearest place on the beam, and its direction
void GEPoutre::FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point)
{
    PointToSegmentDistance(OutPoint, Point, Start, End);
    OutNormal = Start - End;
    OutNormal.Normalize();
}

// GEZipLine::FindClosest -- the nearest place on the line, and the way down
void GEZipLine::FindClosest(FVector &OutPoint, FVector &OutNormal, const FVector &Point)
{
    PointToSegmentDistance(OutPoint, Point, Start, End);
    if (Start.Z < End.Z) {
        OutNormal = Start - End;
    } else {
        OutNormal = End - Start;
    }
    OutNormal.Normalize();
}

// GEdge::GEdge -- an edge without flags and tag
GEdge::GEdge() : Flags(0), Tag(NAME_None)
{
}

// GEdge::VirtualSlot3 -- always 0, its meaning is not known
UBOOL GEdge::VirtualSlot3(INT Option)
{
    return 0;
}

// GENarrowLadder::GENarrowLadder -- a ladder whose places are all zero
GENarrowLadder::GENarrowLadder()
{
    Start = GDefaultVector;
    End = GDefaultVector;
    Side = GDefaultVector;
}

// GENarrowLadder::GENarrowLadder -- a ladder between two places
GENarrowLadder::GENarrowLadder(const FVector &InStart, const FVector &InEnd, const FVector &InSide)
{
    Start = InStart;
    End = InEnd;
    Side = InSide;
}

// GENarrowLadder::IsSame -- whether both edges are of one kind and have the same places
UBOOL GENarrowLadder::IsSame(GEdge *Other)
{
    UBOOL bSame = 0;
    if (GetType() == Other->GetType()) {
        GENarrowLadder *Ladder = (GENarrowLadder *)Other;
        bSame = FPointsAreNear(Start, Ladder->Start, SAME_EDGE_DISTANCE)
                && FPointsAreNear(End, Ladder->End, SAME_EDGE_DISTANCE)
                && FPointsAreNear(Side, Ladder->Side, SAME_EDGE_DISTANCE);
    }
    return bSame;
}

// GELedgeGrab::GELedgeGrab -- an edge whose places are both zero
GELedgeGrab::GELedgeGrab()
{
    Start = GDefaultVector;
    End = GDefaultVector;
}

// GELedgeGrab::GELedgeGrab -- an edge between two places
GELedgeGrab::GELedgeGrab(const FVector &InStart, const FVector &InEnd)
{
    Start = InStart;
    End = InEnd;
}

// GELedgeGrab::IsSame -- whether both edges are of one kind and have the same places
UBOOL GELedgeGrab::IsSame(GEdge *Other)
{
    UBOOL bSame = 0;
    if (GetType() == Other->GetType()) {
        GELedgeGrab *Ledge = (GELedgeGrab *)Other;
        bSame = FPointsAreNear(Start, Ledge->Start, SAME_EDGE_DISTANCE)
                && FPointsAreNear(End, Ledge->End, SAME_EDGE_DISTANCE);
    }
    return bSame;
}

// GEHandOverHand::GEHandOverHand -- a pipe to hang from whose places are both zero
GEHandOverHand::GEHandOverHand()
{
}

// GEHandOverHand::GEHandOverHand -- a pipe to hang from between two places
GEHandOverHand::GEHandOverHand(const FVector &InStart, const FVector &InEnd) : GELedgeGrab(InStart, InEnd)
{
}

// GERapel::GERapel -- a place for a rope whose places are both zero
GERapel::GERapel()
{
}

// GERapel::GERapel -- a place for a rope between two places
GERapel::GERapel(const FVector &InStart, const FVector &InEnd) : GELedgeGrab(InStart, InEnd)
{
}

// GEPoutre::GEPoutre -- a beam whose places are both zero
GEPoutre::GEPoutre()
{
}

// GEPoutre::GEPoutre -- a beam between two places
GEPoutre::GEPoutre(const FVector &InStart, const FVector &InEnd) : GELedgeGrab(InStart, InEnd)
{
}

// GEFence::GEFence -- a fence whose places are both zero
GEFence::GEFence()
{
}

// GEFence::GEFence -- a fence between two places
GEFence::GEFence(const FVector &InStart, const FVector &InEnd) : GELedgeGrab(InStart, InEnd)
{
}

// GEZipLine::GEZipLine -- a zip line whose places are both zero
GEZipLine::GEZipLine()
{
}

// GEZipLine::GEZipLine -- a zip line between two places
GEZipLine::GEZipLine(const FVector &InStart, const FVector &InEnd) : GELedgeGrab(InStart, InEnd)
{
}

// GEPole::GEPole -- a pole whose places are both zero
GEPole::GEPole()
{
}

// GEPole::GEPole -- a pole between two places
GEPole::GEPole(const FVector &InStart, const FVector &InEnd) : GELedgeGrab(InStart, InEnd)
{
}

// GEPipe::GEPipe -- a pipe whose places are all zero
GEPipe::GEPipe()
{
}

// GEPipe::GEPipe -- a pipe between two places
GEPipe::GEPipe(const FVector &InStart, const FVector &InEnd, const FVector &InSide)
    : GENarrowLadder(InStart, InEnd, InSide)
{
}

// GENarrowGap::GENarrowGap -- a narrow gap whose places are all zero
GENarrowGap::GENarrowGap()
{
}

// GENarrowGap::GENarrowGap -- a narrow gap between two places
GENarrowGap::GENarrowGap(const FVector &InStart, const FVector &InEnd, const FVector &InSide)
    : GENarrowLadder(InStart, InEnd, InSide)
{
}
