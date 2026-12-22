// versus_trail_emitter_indices.cpp -- the indices of a trail emitter's ribbons
//
// The name of the buffer class is invented: its vtable is at 0x10c04950.
#include "versus_sprite_emitter_fill.h"
#include "versus_trail_emitter_types.h"

#pragma pack(push, 4)

// The indices of one emitter, filled in when the device asks for them.
class FTrailIndexBuffer {
public:
    void GetContents(void *Dest);                           // slot 3

    void *unk_0;                                            // the vtable
    UTrailEmitter *Emitter;
    INT NumIndices;
    unsigned __int64 CacheId;
};

#pragma pack(pop)

// Writes the two triangles between each pair of neighbouring points.
void FTrailIndexBuffer::GetContents(void *Dest)
{
    _WORD *Index = (_WORD *)Dest;
    INT Point = 0;
    for (INT i = 0; i < Emitter->ActiveParticles; i++) {
        if ((Emitter->Particles(i).Flags & 1) && Emitter->TrailInfo(i).NumPoints > 1) {
            for (INT Sheet = 0; Sheet < (Emitter->UseCrossedSheets ? 2 : 1); Sheet++) {
                for (INT j = 0; j < Emitter->TrailInfo(i).NumPoints - 1; j++) {
                    *Index++ = Point * 2;
                    *Index++ = Point * 2 + 1;
                    *Index++ = Point * 2 + 2;
                    *Index++ = Point * 2 + 2;
                    *Index++ = Point * 2 + 1;
                    *Index++ = Point * 2 + 3;
                    Point++;
                }
                Point++;
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
void (FTrailIndexBuffer::*GDriverIndices)(void *) = &FTrailIndexBuffer::GetContents;
