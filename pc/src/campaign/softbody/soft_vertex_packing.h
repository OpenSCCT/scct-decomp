// soft_vertex_packing.h -- how the ropes write the packed fields of a FSoftBodyVertex
//
// Every name is invented.
#ifndef CAMPAIGN_SOFTBODY_SOFT_VERTEX_PACKING_H
#define CAMPAIGN_SOFTBODY_SOFT_VERTEX_PACKING_H

// A unit vector as three bytes, X in the highest: -1 is 0.5 and 1 is 255.5.
inline DWORD PackNormal(const FVector &Normal)
{
    return ((INT)(Normal.X * 127.5f + 128.f) << 8 | (INT)(Normal.Y * 127.5f + 128.f)) << 8 |
           (INT)(Normal.Z * 127.5f + 128.f);
}

// Value held between Low and High.
inline INT ClampToRange(INT Value, INT Low, INT High)
{
    return Value < Low ? Low : Value > High ? High : Value;
}

// A texture coordinate as a vertex keeps it: 2048 is 1.
inline short PackTexCoord(FLOAT Value)
{
    return ClampToRange((INT)(Value * 2048.f), -32768, 32767);
}

#endif
