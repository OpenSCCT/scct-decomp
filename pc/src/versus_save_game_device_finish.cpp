// versus_save_game_device_finish.cpp -- finishing an operation of the save game device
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

// USaveGameDevice::FinishOp: takes the running operation off the queue and starts the next one
void USaveGameDevice::FinishOp(INT Op)
{
    if (NumQueued) {
        if (QueuedOps[0] != Op)
            return;
        OpFinished[Op] = 1;
        for (INT i = 1; i < NumQueued; i++) {
            QueuedOps[i - 1] = QueuedOps[i];
            QueuedStatus[i - 1] = QueuedStatus[i];
        }
        NumQueued--;
    }
    if (NumQueued) {
        OpStep[QueuedOps[0]] = 0;
        Status = QueuedStatus[0];
    }
    StartNextOp();
}

// Scaffolding for the link, not part of the unit.
void Driver_SaveGameDevice(USaveGameDevice *Device, INT Op)
{
    Device->FinishOp(Op);
    Device->FinishOp(Op + 1);
}
