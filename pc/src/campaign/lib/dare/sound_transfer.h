// sound_transfer.h -- moves sound data between memory blocks
#ifndef CAMPAIGN_LIB_DARE_SOUND_TRANSFER_H
#define CAMPAIGN_LIB_DARE_SOUND_TRANSFER_H

#include "resource_players.h"

extern "C" {
#include "sndfile.h"
}

// All names are invented. The error text speaks of a sound transfer handle.
enum BlockKind { BLOCK_INVALID = -2, BLOCK_DEFAULT = 0, BLOCK_MAIN, BLOCK_SOUND, BLOCK_OTHER };
enum TransferState { TRANSFER_INVALID = 0, TRANSFER_FAILED = 1, TRANSFER_PENDING = 2, TRANSFER_DONE = 3 };

#define TRANSFER_MAGIC 0x11223344
#define TRANSFER_ENDED 0x55667788
#define COPY_MAGIC 0x112233
#define COPY_ENDED 0x44556677
#define DEFAULT_TRANSFER_MAGIC 0x99887766
#define DEFAULT_TRANSFER_ENDED 0x55443322

// A copy within the main memory.
struct MemoryCopy {
    const void *source;
    void *target;
    unsigned long size;
    unsigned long magic;
    unsigned long unk_10;
};

// A transfer that involves a block of the platform.
struct DefaultTransfer {
    unsigned long magic;
    MemoryCopy *copy;
};

struct SoundTransfer {
    unsigned long magic;
    long block;
    void *transfer;
};

MemoryCopy *BeginMemoryCopy(const void *source, void *target, unsigned long size);
int UpdateMemoryCopy(MemoryCopy *copy);
void *AllocateBlock(unsigned long size, long owner, long block);
void FreeBlock(void *memory, long block);
unsigned long ReadFileToBlock(SndFile file, unsigned long size, void *target, long block);

// What a platform provides for its own kinds of memory.
void *AllocateDefaultBlock(unsigned long size, long owner, long block);
void FreeDefaultBlock(void *memory, long block);
DefaultTransfer *BeginDefaultTransfer(const void *source, void *target, unsigned long size, long block);
int UpdateDefaultTransfer(DefaultTransfer *transfer);
unsigned long ReadFileToDefaultBlock(SndFile file, unsigned long size, void *target, long block);

#endif
