// sound_bank_loader.h -- loads and unloads a sound bank in small steps
#ifndef CAMPAIGN_LIB_DARE_SOUND_BANK_LOADER_H
#define CAMPAIGN_LIB_DARE_SOUND_BANK_LOADER_H

#include "sound_maps.h"

// All names are invented.

#define BANK_NAME_SIZE 0x21
#define READ_BLOCK_COUNT 2

struct ResourceLoad;
struct SoundStreamRequest;
struct SoundTransfer;

// The start of a bank file.
struct BankHeader {
    long version;
    long event_count;
    long resource_count;
    long block_count;
    long data_size;
    long unk_14[2];
};

// A piece of memory that holds the data of several resources.
struct BankBlock {
    long kind;
    union {
        unsigned long size;         // in the file
        unsigned char *data;        // once it is loaded
    };
};

enum BankState {
    BANK_LOAD_REQUESTED = 1,
    BANK_LOADING = 2,
    BANK_LOADED = 3,
    BANK_LOAD_ABORTED = 4,
    BANK_UNLOAD_REQUESTED = 5,
    BANK_UNLOADING = 6,
    BANK_RELOAD_REQUESTED = 7,
    BANK_UNLOADED = 8
};

struct SoundBank {
    int is_loaded;
    long pending_count;             // guess: loads that bank sets asked for
    unsigned long set_count;        // the bank sets that use it
    char name[0x24];
    BankHeader *header;
    SoundEvent *events;
    tdstBlockResourceMem *resources;
    BankBlock *blocks;
    unsigned char *data;
    long state;
    int keeps_copy;
    SoundEvent *event_copy;
    ResourceDisk *resource_copy;
    BankBlock *block_copy;
    unsigned char *data_copy;
};

// The memory that a part of the file is read to.
struct ReadBlock {
    unsigned char *memory;
    unsigned long size;
};

enum LoaderStatus {
    LOADER_IDLE = 0,
    LOADER_BUSY = 1,
    LOADER_FAILED = 2,
    LOADER_DONE = 3
};

class BankLoader {
public:
    BankLoader();
    ~BankLoader();
    static void *operator new(unsigned int size);
    static void operator delete(void *memory);

    void Start(SoundBank *bank);
    int IsIdle();
    LoaderStatus GetStatus();
    SoundBank *GetBank();
    void Abort();
    void Update();

private:
    enum State {
        STATE_START,
        STATE_OPEN_FILE,
        STATE_READ_HEADER,
        STATE_WAIT_HEADER,
        STATE_CHECK_HEADER,
        STATE_READ_EVENTS,
        STATE_WAIT_EVENTS,
        STATE_READ_RESOURCES,
        STATE_WAIT_RESOURCES,
        STATE_READ_DATA,
        STATE_WAIT_DATA,
        STATE_READ_BLOCK_LIST,
        STATE_WAIT_BLOCK_LIST,
        STATE_START_BLOCK,
        STATE_CONTINUE_BLOCK,
        STATE_WAIT_BLOCK,
        STATE_LOAD_RESOURCES,
        STATE_INIT_EVENTS,
        STATE_FREE_BLOCKS,
        STATE_FAILED,
        STATE_CLEANED_UP,
        STATE_LOADED
    };
    enum CleanupStep {
        CLEANUP_NONE,
        CLEANUP_STREAM,
        CLEANUP_TRANSFER,
        CLEANUP_EVENTS,
        CLEANUP_RESOURCES,
        CLEANUP_BLOCKS,
        CLEANUP_MEMORY
    };

    void Reset(int is_new);
    void Begin();
    void OpenFile();
    void UpdateRead();
    void StartBlockRead();
    void StartBlockTransfer();
    void UpdateBlockRead();
    void UpdateBlockTransfer();
    void InitEvents();
    void FreeEmptyBlocks();
    void Finish();
    void CleanUpStream();
    void CleanUpTransfer();
    void CleanUpEvents();
    void CleanUpResources();
    void CleanUpBlocks();
    void CleanUpMemory();
    void LoadResources();
    void CleanUp();
    void StartBlock();
    void WaitBlock();
    void WaitBlockList();
    void ContinueBlock();
    void ReadBlockList();
    void WaitData();
    void ReadData();
    void WaitResources();
    void ReadResources();
    void WaitEvents();
    void ReadEvents();
    void CheckHeader();
    void WaitHeader();
    void ReadHeader();

    int is_idle;
    long state;
    long cleanup_step;
    SoundBank *bank;
    ResourceDisk *resource_disks;
    BankHeader *header;
    struct SoundStreamRequest *stream;
    int is_read_done;
    unsigned long file_offset;
    unsigned long read_size;
    unsigned long read_count;
    unsigned char *read_position;
    unsigned char *read_target;
    int is_transfer_done;
    long read_block;
    long transfer_block;
    unsigned long block_size;
    ReadBlock read_blocks[READ_BLOCK_COUNT];
    unsigned long block_read_size;
    unsigned long block_transferred_size;
    SoundTransfer *transfer;
    long block_index;
    long resource_index;
    long unk_68;
    long unloaded_resource_index;
    long unloaded_block_index;
    ResourceLoad *resource_load;
};

class BankUnloader {
public:
    BankUnloader();
    ~BankUnloader();
    static void *operator new(unsigned int size);
    static void operator delete(void *memory);

    void Reset();
    void Start(SoundBank *bank);
    int IsIdle();
    LoaderStatus GetStatus();
    void Update();

private:
    enum State {
        STATE_START,
        STATE_STOP_SOUNDS,
        STATE_FREE_RESOURCES,
        STATE_FREE_BLOCKS,
        STATE_DONE
    };

    void Begin();
    void StopSounds();
    void FreeResources();
    void FreeBlocks();
    void Finish();

    int is_idle;
    long state;
    SoundBank *bank;
    long block_index;
    long resource_index;
};

#endif
