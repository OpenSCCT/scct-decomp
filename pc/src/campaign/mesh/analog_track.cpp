// analog_track.cpp -- the keys of one bone in one animation are stored in fewer bytes
#include "../core/app_memory.h"
#include "../core/memory_allocator.h"
#include "analog_track.h"

// MakeAnalogTrackSmall: moves the keys into one block of memory. The name is invented after the tag of the block.
void MakeAnalogTrackSmall(const FPackedAnalogTrack &Packed, FAnalogTrackSmall &Small)
{
    GMalloc->Free(Small.Data);
    Small.TimeBytes = 0;
    Small.QuatBytes = 0;
    Small.PositionBytes = 0;
    Small.Data = 0;
    Small.TimeBytes = Packed.KeyTimes.Num();
    Small.QuatBytes = Packed.KeyQuats.Num();
    Small.PositionBytes = Packed.KeyPositions.Num();
    INT Size = Small.TimeBytes + Small.QuatBytes + Small.PositionBytes;
    if (Size) {
        Small.Data = (BYTE *)GMalloc->Malloc(Size, L"AnalogTrackSmall");
        appMemcpy(Small.Data, &Packed.KeyTimes(0), Small.TimeBytes);
        appMemcpy(Small.Data + Small.TimeBytes, &Packed.KeyQuats(0), Small.QuatBytes);
        appMemcpy(Small.Data + Small.TimeBytes + Small.QuatBytes, &Packed.KeyPositions(0), Small.PositionBytes);
    } else {
        Small.Data = 0;
    }
}

// PackAnalogTrack: stores the keys of a bone in fewer bytes. The name is invented.
void PackAnalogTrack(const FAnalogTrack &Track, FPackedAnalogTrack &Packed, UBOOL bShortQuats, UBOOL bFloatPositions, UBOOL bWordTimes)
{
    if (bWordTimes) {
        Packed.KeyTimes.Add(Track.KeyTimes.Num() * sizeof(_WORD));
        _WORD *Times = (_WORD *)&Packed.KeyTimes(0);
        for (INT i = 0; i < Track.KeyTimes.Num(); i++)
            Times[i] = Track.KeyTimes(i);
    } else {
        Packed.KeyTimes.Add(Track.KeyTimes.Num());
        BYTE *Times = (BYTE *)&Packed.KeyTimes(0);
        for (INT i = 0; i < Track.KeyTimes.Num(); i++)
            Times[i] = (BYTE)Track.KeyTimes(i);
    }
    if (bShortQuats) {
        Packed.KeyQuats.Add(Track.KeyQuats.Num() * sizeof(FCompressedQuat32));
        FCompressedQuat32 *Quats = (FCompressedQuat32 *)&Packed.KeyQuats(0);
        for (INT i = 0; i < Track.KeyQuats.Num(); i++)
            Quats[i] = FCompressedQuat32(Track.KeyQuats(i));
    } else {
        Packed.KeyQuats.Add(Track.KeyQuats.Num() * sizeof(FCompressedQuat48));
        FCompressedQuat48 *Quats = (FCompressedQuat48 *)&Packed.KeyQuats(0);
        for (INT i = 0; i < Track.KeyQuats.Num(); i++)
            Quats[i] = FCompressedQuat48(Track.KeyQuats(i));
    }
    if (bFloatPositions) {
        Packed.KeyPositions.Add(Track.KeyPositions.Num() * sizeof(FVector));
        appMemcpy(&Packed.KeyPositions(0), &Track.KeyPositions(0), Packed.KeyPositions.Num());
    } else {
        Packed.KeyPositions.Add(Track.KeyPositions.Num() * sizeof(FCompressedPosition));
        FCompressedPosition *Positions = (FCompressedPosition *)&Packed.KeyPositions(0);
        for (INT i = 0; i < Track.KeyPositions.Num(); i++)
            Positions[i] = FCompressedPosition(Track.KeyPositions(i));
    }
}
