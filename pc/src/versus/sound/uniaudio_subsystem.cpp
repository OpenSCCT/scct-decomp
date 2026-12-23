// uniaudio_subsystem.cpp -- destruction of the UNIAudio sound device and its arrays
//
// Four of the arrays share two destructors, which are recorded under the element sizes. This file
// keeps its own short declarations for that; sound/uniaudio_subsystem.h has the full classes.
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"
#include "../static_mesh/static_mesh_arrays.h"

class FSArray {
public:
    void *Data;
    INT ArrayNum;
    ~FSArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);     // RVA 0x11aa0
};

template<class T> class TSArray : public FSArray {
public:
    ~TSArray() { Remove(0, ArrayNum, sizeof(T)); }
};

struct FSoundSource { BYTE unk_0[0x68]; };
struct FSoundRecord_28 { BYTE unk_0[0x28]; };
struct FSoundRecord_4 { BYTE unk_0[0x4]; };
struct FChatterState { BYTE unk_0[0xc]; };

class FSoundDevice {
public:
    BYTE                     unk_0[0x8];
    TSArray<FSoundSource>    Sources;       // +0x8
    TSArray<FSoundRecord_28> unk_10;
    TSArray<FSoundRecord_28> unk_18;
    BYTE                     unk_20[0x20];
    TSArray<FSoundRecord_4>  unk_40;
    TSArray<FChatterState>   Chatters;      // +0x48
    BYTE                     unk_50[0x10];
};

// Scaffolding for the link, not part of the unit.
void Driver_DestroySoundDevice(FSoundDevice *First, FSoundDevice *Second)
{
    First->~FSoundDevice();
    Second->~FSoundDevice();
}
