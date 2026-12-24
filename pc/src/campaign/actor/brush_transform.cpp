// brush_transform.cpp -- where a brush stands, how it is scaled, and the coordinate systems that follow from it
#include "../engine/editor_globals.h"
#include "../level/model.h"
#include "volumes.h"

// ABrush::InitPosRotScale: puts the brush at the origin of the world, without a scale. The name is that of the Versus
// function.
void ABrush::InitPosRotScale()
{
    MainScale = GMath.UnitScale;
    PostScale = GMath.UnitScale;
    Location = GDefaultVector;
    Rotation = FRotator(0, 0, 0);
    PrePivot = GDefaultVector;
}

// ABrush::ToWorld: the coordinate system that takes a point of the brush into the world.
FCoords ABrush::ToWorld() const
{
    return GMath.UnitCoords / -PrePivot / MainScale / Rotation / PostScale / Location;
}

// ABrush::ToLocal: the coordinate system that takes a point of the world into the brush. The game computes it once.
FCoords ABrush::ToLocal() const
{
    if (GIsEditor || (WorldCoords.XAxis.X == 0.0f && WorldCoords.XAxis.Y == 0.0f && WorldCoords.XAxis.Z == 0.0f)) {
        WorldCoords = GMath.UnitCoords * Location * PostScale * Rotation * MainScale * -PrePivot;
    }
    return WorldCoords;
}

// ABrush::CopyPosRotScaleFrom: takes over the place and the scale of another brush. The name is that of the Versus
// function.
void ABrush::CopyPosRotScaleFrom(ABrush *Other)
{
    Location = Other->Location;
    Rotation = Other->Rotation;
    PrePivot = Other->PrePivot;
    MainScale = Other->MainScale;
    PostScale = Other->PostScale;
    Brush->UpdateAfterCopy();
}
