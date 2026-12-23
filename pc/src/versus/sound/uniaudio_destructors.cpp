// uniaudio_destructors.cpp -- the UNIAudio subsystem's destructor
//
// The unit was recorded through a link that knows only the virtual functions declared here, so
// this file keeps its own short declarations. sound/uniaudio_subsystem.h has the full classes.
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"
#include "../static_mesh/static_mesh_arrays.h"
#include "../core/exec.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

class FOutputDevice;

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

class USubsystem : public UObject {
public:
    virtual ~USubsystem();
};

class UAudioSubsystem : public USubsystem, public FExec {
public:
    virtual ~UAudioSubsystem();
};

class UUNIAudioSubsystem : public UAudioSubsystem {
public:
    virtual ~UUNIAudioSubsystem();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    BYTE             unk_2c[0x3c];
    TArray<AActor *> unk_68;
    BYTE             unk_74[0x8c];
    FSoundDevice     Device;                // +0x100
    BYTE             unk_160[0x80];
};

// UUNIAudioSubsystem::~UUNIAudioSubsystem
UUNIAudioSubsystem::~UUNIAudioSubsystem()
{
    ConditionalDestroy();
}
