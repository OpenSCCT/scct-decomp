// water_grid_streams.cpp -- the corners of the grids that water is drawn with, and the objects that
// hold them
#include "water_grids.h"

// FWaterGridStream::GetStreamData: the column and the row of each corner
void FWaterGridStream::GetStreamData(void *Dest, INT First, INT Count)
{
    _WORD *Corner = (_WORD *)Dest;
    for (INT y = 0; y <= Height; y++)
        for (INT x = 0; x <= Width; x++, Corner += 2) {
            Corner[0] = x;
            Corner[1] = y;
        }
    Revision++;
}

// FWaterPatchStream::GetStreamData: the place of each corner, from the middle of the square and in
// half cells
void FWaterPatchStream::GetStreamData(void *Dest, INT First, INT Count)
{
    _WORD *Corner = (_WORD *)Dest;
    DWORD Cells = GetCellCount(Level);
    for (DWORD y = 0; y <= Cells; y++)
        for (DWORD x = 0; x <= Cells; x++, Corner += 2) {
            Corner[0] = x * 2 - Cells;
            Corner[1] = y * 2 - Cells;
        }
    Revision++;
}

// UEVirtualWaterPrimitive::UEVirtualWaterPrimitive: empty buffers
UEVirtualWaterPrimitive::UEVirtualWaterPrimitive() {}

// UEWaterPrimitive::UEWaterPrimitive: empty buffers
UEWaterPrimitive::UEWaterPrimitive() {}

// PatchTemplate::PatchTemplate: empty buffers
PatchTemplate::PatchTemplate() {}

// UEVirtualWaterPrimitive::UEVirtualWaterPrimitive: for an actor that has a size already
UEVirtualWaterPrimitive::UEVirtualWaterPrimitive(AEVirtualWaterPlane *InOwner) : Owner(InOwner)
{
    unk_70 = 0;
    unk_60 = 0;
    unk_64 = 0;
    unk_68 = 0;
    unk_6c = 0;
    if (InOwner->PatchWidth && InOwner->PatchHeight) {
        PatchWidth = InOwner->PatchWidth;
        PatchHeight = InOwner->PatchHeight;
    }
}

// UEWaterPrimitive::UEWaterPrimitive: for an actor
UEWaterPrimitive::UEWaterPrimitive(AEInteractiveWaterInfo *InOwner) : Owner(InOwner) {}

// UEWaterPatch::UEWaterPatch: a square of the grid. Each level halves the number of its corners.
UEWaterPatch::UEWaterPatch(INT InLevel, INT InSizeX, INT InSizeY, INT In7c, const FVector &In34,
                           const FVector &In40, const FVector &In4c, BYTE In2b)
    : unk_28(0), unk_29(1), unk_2a(1), unk_2b(In2b), SizeX(InSizeX), SizeY(InSizeY),
      unk_34(In34), unk_40(In40), unk_4c(In4c), unk_7c(In7c), Level(InLevel)
{
    if (InLevel) {
        SizeX = (InSizeX - 3) >> InLevel;
        SizeY = (InSizeY - 3) >> InLevel;
        SizeX = Max(SizeX, 2) + 3;
        SizeY = Max(SizeY, 2) + 3;
    }
}

// UEWaterPatch::InternalConstructor: makes a square in a place that has the defaults of the class
void UEWaterPatch::InternalConstructor(void *Place)
{
    if (Place)
        new (Place) UEWaterPatch();
}
