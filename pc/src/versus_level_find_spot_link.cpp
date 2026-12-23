// versus_level_find_spot_link.cpp -- bodies the level's point checks need in the link
//
// Not a reconstruction and never a unit: the link takes register conventions from these bodies.
#include "versus_level_collision_layout.h"

// 0x406b0 (versus_vd3_item_0152.cpp)
inline FVector FVector::operator-=(const FVector &V)
{
    X -= V.X;
    Y -= V.Y;
    Z -= V.Z;
    return *this;
}

// 0x57830 (versus_scene_render_memory.cpp)
__declspec(noinline) inline void FMemStack::FreeChunks(FTaggedMemory *NewTopChunk)
{
    while (TopChunk != NewTopChunk) {
        FTaggedMemory *RemoveChunk = TopChunk;
        TopChunk = TopChunk->Next;
        RemoveChunk->Next = UnusedChunks;
        UnusedChunks = RemoveChunk;
    }
    if (TopChunk) {
        Top = TopChunk->Data;
        End = Top + TopChunk->DataSize;
    } else {
        Top = 0;
        End = 0;
    }
}

// 0x11aeb0 (versus_vd6_item_0382.cpp)
INT ULevel::CheckSlice(FVector &Adjusted, const FVector &Extent, INT &bKeepTrying)
{
    FCheckResult Hit(1.f);

    FVector SliceExtent = Extent;
    SliceExtent.Z = 1.f;
    bKeepTrying = 0;
    if (!SinglePointCheck(Hit, Adjusted, SliceExtent, 0, GetLevelInfo()))
    {
        FVector ZExtent(0.f, 0.f, Extent.Z);
        SingleLineCheck(Hit, 0, Adjusted - ZExtent * 2.f, Adjusted, 0x86, SliceExtent);
        FVector Normal = Hit.Normal;
        Normal.Z = 0.f;

        if (!Hit.Actor || Hit.Time > 0.5f)
        {
            if (!Hit.Actor)
            {
                Adjusted = Adjusted - ZExtent;
            }
            else
            {
                Adjusted -= ZExtent * (2.f * Hit.Time - 1.f);
                Adjusted.Z += 1.f;
            }

            if (!SinglePointCheck(Hit, Adjusted, Extent, 0, GetLevelInfo()))
            {
                SingleLineCheck(Hit, 0, Adjusted + ZExtent, Adjusted, 0x86, Extent);
                if (!Hit.Actor)
                    Adjusted = Adjusted + ZExtent;
                else
                    Adjusted = Hit.Location;
                return 1;
            }
            else
            {
                Adjusted = Adjusted + Normal * Extent.X;
                return !SinglePointCheck(Hit, Adjusted, Extent, 0, GetLevelInfo());
            }
        }
        else
        {
            Adjusted += ZExtent * (2.f * (0.5f - Hit.Time));
            Adjusted.Z += 1.f;
            if (!SinglePointCheck(Hit, Adjusted, Extent, 0, GetLevelInfo()))
                return 1;
            Adjusted += Normal * Extent.X;
            return !SinglePointCheck(Hit, Adjusted, Extent, 0, GetLevelInfo());
        }
    }

    bKeepTrying = 1;
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_FreeChunks(FMemStack *Mem, FMemStack::FTaggedMemory *Chunk)
{
    Escape(&FMemStack::UnusedChunks);
    Mem->FreeChunks(Chunk);
}
