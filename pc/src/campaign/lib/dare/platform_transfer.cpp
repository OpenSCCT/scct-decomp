// platform_transfer.cpp -- the memory kinds of the PC, which are all the main memory

#include "sound_transfer.h"

// AllocateDefaultBlock: the PC takes the main memory for every kind
void *AllocateDefaultBlock(unsigned long size, long owner, long block)
{
    return AllocateBlock(size, owner, BLOCK_MAIN);
}

// FreeDefaultBlock: the PC takes the main memory for every kind
void FreeDefaultBlock(void *memory, long block)
{
    FreeBlock(memory, BLOCK_MAIN);
}

// BeginDefaultTransfer: the PC copies within the main memory
DefaultTransfer *BeginDefaultTransfer(const void *source, void *target, unsigned long size, long block)
{
    DefaultTransfer *transfer = (DefaultTransfer *)SND_fn_pvMallocSnd(sizeof(DefaultTransfer));

    if (!transfer) {
        SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError, "Problem while Allocating memory.", 3);
        return 0;
    }
    transfer->magic = DEFAULT_TRANSFER_MAGIC;
    transfer->copy = BeginMemoryCopy(source, target, size);
    if (!transfer->copy) {
        SND_fn_vFreeSnd(transfer);
        return 0;
    }
    return transfer;
}

// UpdateDefaultTransfer: goes on with the copy and ends the transfer when it is done
int UpdateDefaultTransfer(DefaultTransfer *transfer)
{
    if (transfer && transfer->magic == DEFAULT_TRANSFER_MAGIC) {
        int state = UpdateMemoryCopy(transfer->copy);
        if (state == TRANSFER_FAILED || state == TRANSFER_INVALID || state == TRANSFER_DONE) {
            transfer->magic = DEFAULT_TRANSFER_ENDED;
            SND_fn_vFreeSnd(transfer);
        }
        return state;
    }
    SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid sound transfer handle.");
    return TRANSFER_INVALID;
}

// ReadFileToDefaultBlock: the PC takes the main memory for every kind
unsigned long ReadFileToDefaultBlock(SndFile file, unsigned long size, void *target, long block)
{
    return ReadFileToBlock(file, size, target, BLOCK_MAIN);
}
