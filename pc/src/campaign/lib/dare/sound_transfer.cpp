// sound_transfer.cpp -- moves sound data between memory blocks

#include "sound_transfer.h"

// BeginMemoryCopy: prepares a copy within the main memory
MemoryCopy *BeginMemoryCopy(const void *source, void *target, unsigned long size)
{
    MemoryCopy *copy = (MemoryCopy *)SND_fn_pvMallocSnd(sizeof(MemoryCopy));

    if (!copy) {
        SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError, "Problem while Allocating memory.", 3);
        return 0;
    }
    copy->source = source;
    copy->target = target;
    copy->size = size;
    copy->magic = COPY_MAGIC;
    return copy;
}

// UpdateMemoryCopy: makes the copy and ends it
int UpdateMemoryCopy(MemoryCopy *copy)
{
    if (copy && copy->magic == COPY_MAGIC) {
        SND_fn_vMemCopySnd(copy->target, copy->source, copy->size);
        copy->magic = COPY_ENDED;
        SND_fn_vFreeSnd(copy);
        return TRANSFER_DONE;
    }
    SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid sound transfer handle.");
    return TRANSFER_INVALID;
}

// AllocateBlock: allocates memory of the given kind
void *AllocateBlock(unsigned long size, long owner, long block)
{
    switch (block) {
    case BLOCK_DEFAULT:
    case BLOCK_SOUND:
    case BLOCK_OTHER:
        return AllocateDefaultBlock(size, owner, block);
    case BLOCK_MAIN:
        return SND_fn_pvMallocSnd(size);
    }
    return 0;
}

// FreeBlock: frees memory of the given kind
void FreeBlock(void *memory, long block)
{
    switch (block) {
    case BLOCK_DEFAULT:
    case BLOCK_SOUND:
    case BLOCK_OTHER:
        FreeDefaultBlock(memory, block);
        break;
    case BLOCK_MAIN:
        if (memory) {
            SND_fn_vFreeSnd(memory);
        }
        break;
    }
}

// BeginTransfer: prepares a transfer into memory of the given kind
SoundTransfer *BeginTransfer(const void *source, void *target, unsigned long size, long block)
{
    SoundTransfer *transfer = (SoundTransfer *)SND_fn_pvMallocSnd(sizeof(SoundTransfer));

    if (!transfer) {
        SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError, "Problem while Allocating memory.", 3);
        return 0;
    }
    transfer->magic = TRANSFER_MAGIC;
    transfer->block = block;
    switch (block) {
    case BLOCK_DEFAULT:
    case BLOCK_SOUND:
    case BLOCK_OTHER:
        transfer->transfer = BeginDefaultTransfer(source, target, size, block);
        break;
    case BLOCK_MAIN:
        transfer->transfer = BeginMemoryCopy(source, target, size);
        break;
    default:
        SND_fn_vFreeSnd(transfer);
        return 0;
    }
    if (!transfer->transfer) {
        SND_fn_vFreeSnd(transfer);
        return 0;
    }
    return transfer;
}

// UpdateTransfer: goes on with a transfer and ends it when it is done
int UpdateTransfer(SoundTransfer *transfer)
{
    if (transfer && transfer->magic == TRANSFER_MAGIC) {
        int state;
        switch (transfer->block) {
        case BLOCK_DEFAULT:
        case BLOCK_SOUND:
        case BLOCK_OTHER:
            state = UpdateDefaultTransfer((DefaultTransfer *)transfer->transfer);
            break;
        case BLOCK_MAIN:
            state = UpdateMemoryCopy((MemoryCopy *)transfer->transfer);
            break;
        default:
            state = TRANSFER_INVALID;
            break;
        }
        if (state == TRANSFER_FAILED || state == TRANSFER_INVALID || state == TRANSFER_DONE) {
            transfer->magic = TRANSFER_ENDED;
            SND_fn_vFreeSnd(transfer);
        }
        return state;
    }
    SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid sound transfer handle.");
    return TRANSFER_INVALID;
}

// ReadFileToBlock: reads a part of a file into memory of the given kind
unsigned long ReadFileToBlock(SndFile file, unsigned long size, void *target, long block)
{
    switch (block) {
    case BLOCK_DEFAULT:
    case BLOCK_SOUND:
    case BLOCK_OTHER:
        return ReadFileToDefaultBlock(file, size, target, block);
    case BLOCK_MAIN:
        if (file != (SndFile)-1) {
            return SND_fn_ulReadFileSnd(file, size, target);
        }
        break;
    }
    return 0;
}

// IsDefaultBlock: whether the kind of block is allocated by the platform
int IsDefaultBlock(long block)
{
    switch (block) {
    case BLOCK_DEFAULT:
        return 0;
    case BLOCK_MAIN:
        return 0;
    case BLOCK_SOUND:
        return 1;
    default:
        SND_fn_vDisplayError(E_uwSndFatalErr, "ERROR: Invalid SubBlock Id.");
        return 0;
    }
}
