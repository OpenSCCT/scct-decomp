// analog_views.h -- the keys of one bone in one animation, with the functions that this folder's code needs.
//
// VIEW: all structures here are those of mesh/analog_track.h, to be joined with that header.
// The names are invented after the string "AnalogTrackSmall".
#ifndef CAMPAIGN_MESH_ANALOG_VIEWS_H
#define CAMPAIGN_MESH_ANALOG_VIEWS_H

#include "../core/containers.h"
#include "compressed_quat.h"

// A position of a bone in hundredths: 6 bytes
struct FCompressedPosition {
    short X;
    short Y;
    short Z;

    FCompressedPosition(const FVector &Position)
        : X((INT)(Position.X * 100.f)), Y((INT)(Position.Y * 100.f)), Z((INT)(Position.Z * 100.f)) {}
    FVector Unpack() const { return FVector(X * 0.01f, Y * 0.01f, Z * 0.01f); }
};

// The keys as they are made: 0x18 bytes
struct FAnalogTrack {
    TSArray<FQuat>   KeyQuats;              // 0x0
    TSArray<FVector> KeyPositions;          // 0x8
    TSArray<_WORD>   KeyTimes;              // 0x10
};

// The keys in fewer bytes: 0x18 bytes
struct FPackedAnalogTrack {
    TSArray<BYTE> KeyQuats;                 // 0x0, FCompressedQuat32 or FCompressedQuat48
    TSArray<BYTE> KeyPositions;             // 0x8, FVector or FCompressedPosition
    TSArray<BYTE> KeyTimes;                 // 0x10, _WORD or BYTE

    FPackedAnalogTrack() {}
    INT Release();                                                                          // 0xdb4a0
};

// The same in one block of memory: 0xc bytes
struct FAnalogTrackSmall {
    _WORD TimeBytes;
    _WORD QuatBytes;
    _WORD PositionBytes;
    BYTE *Data;                             // the times, the turns and the positions, one after the other

    INT Release();                                                                          // 0xd2a60
};

extern INT GReleasedTracks;                 // 0x111f8af8
extern INT GReleasedTrackBytes;             // 0x111f8af4

void PackAnalogTrack(const FAnalogTrack &Track, FPackedAnalogTrack &Packed, UBOOL bShortQuats, UBOOL bFloatPositions,
                     UBOOL bWordTimes);                                                     // 0xda6c0
void MakeAnalogTrackSmall(const FPackedAnalogTrack &Packed, FAnalogTrackSmall &Small);      // 0xd02a0

#endif // CAMPAIGN_MESH_ANALOG_VIEWS_H
