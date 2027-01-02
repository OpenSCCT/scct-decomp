// track_blocks.cpp -- the block of memory with the keys of a bone
#include "skeletal_views.h"

// VIEW: part of FAnalogTrackSmall, to be joined with mesh/analog_track.h: the keys in one block of memory and how it ends. The
// name is invented.
struct FTrackBlock {
    _WORD TimeBytes;
    _WORD QuatBytes;
    _WORD PositionBytes;
    BYTE *Data;                             // the times, the turns and the positions, one after the other

    ~FTrackBlock() { GMalloc->Free(Data); }
    void operator delete(void *Object) { GMalloc->Free(Object); }
    void Empty();
};

// FTrackBlock::Empty: gives the keys back. The name is invented.
void FTrackBlock::Empty()
{
    GMalloc->Free(Data);
    Data = 0;
    TimeBytes = 0;
    QuatBytes = 0;
    PositionBytes = 0;
}

// The deletion of one block makes the compiler write the deleting destructor. Retail has that function without a caller.
inline void DeleteTrackBlock(FTrackBlock *Block)
{
    delete Block;
}
extern void (*const DeleteBlock)(FTrackBlock *) = DeleteTrackBlock;
