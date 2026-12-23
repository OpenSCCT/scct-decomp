// versus_save_game_device_init.cpp -- the empty operation queue of the save game device
//
// The class is the base of UPCSaveGameDevice. Each operation has a number; a menu starts one and
// asks later whether it has finished. All names but the class are invented.
#include "versus_build.h"
#include "unreal_types.h"


#define SLOT(n) virtual void VirtualSlot##n();

class USaveGameDevice {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21)
    virtual void Init(void *InOwner);
    SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27)
    virtual void StartNextOp();

    void FinishOp(INT Op);

    BYTE  unk_04[0x2c];
    void *Owner;
    INT   OpFinished[7];            // by operation number
    INT   Status;                   // result of the running operation
    BYTE  unk_54[0x98 - 0x54];
    INT   OpStep[7];                // by operation number
    INT   QueuedOps[16];
    INT   QueuedStatus[16];
    INT   NumQueued;
};
#undef SLOT

// USaveGameDevice::Init
void USaveGameDevice::Init(void *InOwner)
{
    Owner = InOwner;
    NumQueued = 0;
    for (INT Op = 0; Op < 7; Op++) {
        OpStep[Op] = 0;
        OpFinished[Op] = 1;
    }
}
