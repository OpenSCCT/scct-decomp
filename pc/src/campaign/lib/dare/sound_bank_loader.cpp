// sound_bank_loader.cpp -- loads and unloads a sound bank in small steps

#include "sound_bank_loader.h"
#include "resource_load.h"

extern "C" {
#include "snddata.h"
#include "sound_stream.h"
}

#include "sound_project.h"

#include <stdio.h>
#include <string.h>

// All names are invented unless a message of the program says otherwise.

#define READ_BLOCK_SIZE 0x8000
#define NO_READ_BLOCK (-2)
#define NO_LOAD ((ResourceLoad *)-1)
#define ERROR_LEVEL 3
#define ALLOCATION_ERROR() \
    SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError, "Problem while Allocating memory.", ERROR_LEVEL)

int GetPlatformLetter(char *letter);

// BankLoader::Reset: forgets the bank and prepares the memory that the file is read to
void BankLoader::Reset(int is_new)
{
    is_idle = 1;
    state = STATE_START;
    cleanup_step = CLEANUP_NONE;
    bank = 0;
    resource_disks = 0;
    header = 0;
    resource_load = NO_LOAD;
    stream = SOUND_STREAM_INVALID;
    block_index = 0;
    resource_index = 0;
    unk_68 = 0;
    unloaded_resource_index = 0;
    unloaded_block_index = 0;
    is_read_done = 1;
    file_offset = 0;
    read_size = 0;
    read_count = 0;
    read_position = 0;
    read_target = 0;
    transfer = 0;
    block_size = 0;
    block_read_size = 0;
    block_transferred_size = 0;
    read_block = NO_READ_BLOCK;
    transfer_block = NO_READ_BLOCK;
    is_transfer_done = 1;
    read_blocks[0].size = 0;
    read_blocks[1].size = 0;
    if (is_new) {
        read_blocks[0].memory = 0;
        read_blocks[1].memory = 0;
    } else {
        if (!read_blocks[0].memory) {
            read_blocks[0].memory = (unsigned char *)SND_fn_pvMallocSnd(READ_BLOCK_SIZE);
        }
        if (!read_blocks[1].memory) {
            read_blocks[1].memory = (unsigned char *)SND_fn_pvMallocSnd(READ_BLOCK_SIZE);
        }
        if (!read_blocks[0].memory || !read_blocks[1].memory) {
            ALLOCATION_ERROR();
            state = STATE_FAILED;
        }
    }
}

// BankLoader::Start: begins to load a bank
void BankLoader::Start(SoundBank *new_bank)
{
    Reset(0);
    is_idle = 0;
    bank = new_bank;
}

// BankLoader::IsIdle: whether no bank is being loaded
int BankLoader::IsIdle()
{
    return is_idle;
}

// BankLoader::GetStatus: how far the load is; it tells the end only once
LoaderStatus BankLoader::GetStatus()
{
    if (is_idle) {
        return LOADER_IDLE;
    }
    switch (state) {
    case STATE_LOADED:
        is_idle = 1;
        return LOADER_DONE;
    case STATE_CLEANED_UP:
        is_idle = 1;
        return LOADER_FAILED;
    default:
        return LOADER_BUSY;
    }
}

// BankLoader::GetBank: the bank that is being loaded
SoundBank *BankLoader::GetBank()
{
    return bank;
}

// BankLoader::operator new: takes the memory from the sound library
void *BankLoader::operator new(unsigned int size)
{
    return SND_fn_pvMallocSnd(size);
}

// BankLoader::operator delete: gives the memory back to the sound library
void BankLoader::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// BankLoader::Abort: gives the load up
void BankLoader::Abort()
{
    if (state != STATE_CLEANED_UP) {
        state = STATE_FAILED;
    }
}

// BankLoader::Begin: skips a bank that is already there
void BankLoader::Begin()
{
    state = bank->is_loaded ? STATE_LOADED : STATE_OPEN_FILE;
}

// BankLoader::OpenFile: opens the file of the bank
void BankLoader::OpenFile()
{
    char name[0x28];
    char path[0x100];
    char message[0x400];

    SND_fn_vStrncpy(name, bank->name, sizeof(name) - 2);
    strcat(name, ".SBX");
    GetPlatformLetter(&name[strlen(name) - 1]);
    SND_fn_vResolveFileName(name, path, sizeof(path));
    stream = SND_fn_hCreateStreamAsyncSnd(path, -2);
    if (stream == SOUND_STREAM_INVALID) {
        sprintf(message, "Problem while opening the bank file %s.", bank->name);
        SND_fn_vDisplayErrorEx(E_uwSndCannotOpenFile, message, ERROR_LEVEL);
        state = STATE_FAILED;
    } else {
        state = STATE_READ_HEADER;
    }
}

// BankLoader::UpdateRead: takes the data that arrived
void BankLoader::UpdateRead()
{
    unsigned long count;
    char message[0x100];

    if (read_size > 0) {
        unsigned long size = read_size - read_count;
        int result = SND_fn_eSynchStreamAsyncSnd(stream, size, read_position, &count);

        switch (result) {
        case STREAM_READ_PART:
            read_count += count;
            file_offset += count;
            read_position += size;
            if (read_count != read_size) {
                return;
            }
            read_count = 0;
            read_size = 0;
            read_target = 0;
            read_position = 0;
            break;
        case STREAM_READ_END:
            file_offset += count;
            read_count = 0;
            read_size = 0;
            read_target = 0;
            read_position = 0;
            break;
        case STREAM_READ_WAIT:
            read_count += count;
            file_offset += count;
            read_position += count;
            return;
        case STREAM_READ_NOTHING:
            return;
        default:
            sprintf(message, "Unexpected return value %d of SND_fn_eSynchStreamAsyncSnd.", result);
            SND_fn_vDisplayErrorEx(E_uwSndErrorReadingFile, message, ERROR_LEVEL);
            state = STATE_FAILED;
            break;
        }
        is_read_done = 1;
    }
}

// BankLoader::StartBlockRead: asks for the next part of a block
void BankLoader::StartBlockRead()
{
    long index = read_block;

    read_blocks[index].size = block_size - block_read_size;
    if (read_blocks[index].size > READ_BLOCK_SIZE) {
        read_blocks[index].size = READ_BLOCK_SIZE;
    }
    if (!read_blocks[index].memory) {
        ALLOCATION_ERROR();
        state = STATE_FAILED;
        return;
    }
    read_target = read_blocks[index].memory;
    read_position = read_target;
    read_size = read_blocks[index].size;
    is_read_done = 0;
}

// BankLoader::StartBlockTransfer: moves a part of a block to its place
void BankLoader::StartBlockTransfer()
{
    long index = transfer_block;
    unsigned char *target = bank->blocks[block_index - 1].data + block_transferred_size;

    transfer = BeginTransfer(read_blocks[index].memory,
                             target,
                             read_blocks[index].size, bank->blocks[block_index - 1].kind);
    if (!transfer) {
        SND_fn_vDisplayErrorEx(E_uwSndGenericWarning, "Problem while transfering data to memory.",
                               ERROR_LEVEL);
        state = STATE_FAILED;
        return;
    }
    is_transfer_done = 0;
}

// BankLoader::UpdateBlockRead: waits for the part of a block that is being read
void BankLoader::UpdateBlockRead()
{
    if (!is_read_done) {
        UpdateRead();
        if (state != STATE_FAILED && is_read_done) {
            block_read_size += read_blocks[read_block].size;
            if (block_read_size >= block_size) {
                read_block = NO_READ_BLOCK;
            } else {
                read_block = read_block == 0;
            }
            if (transfer_block == NO_READ_BLOCK) {
                transfer_block = 0;
            }
        }
    }
}

// BankLoader::UpdateBlockTransfer: waits for the part of a block that is on its way
void BankLoader::UpdateBlockTransfer()
{
    long index;

    if (transfer) {
        switch (UpdateTransfer(transfer)) {
        case TRANSFER_INVALID:
        case TRANSFER_FAILED:
            is_transfer_done = 1;
            transfer = 0;
            break;
        case TRANSFER_PENDING:
            return;
        case TRANSFER_DONE:
            index = transfer_block;
            block_transferred_size += read_blocks[index].size;
            transfer = 0;
            read_blocks[index].size = 0;
            is_transfer_done = 1;
            if (block_transferred_size >= block_size) {
                transfer_block = NO_READ_BLOCK;
            } else {
                transfer_block = transfer_block == 0;
            }
            return;
        }
        state = STATE_FAILED;
    }
}

// BankLoader::InitEvents: turns the indices of the events into addresses
void BankLoader::InitEvents()
{
    for (long i = 0; i < header->event_count; i++) {
        if (!InitEvent(&bank->events[i], bank->data)) {
            bank->events[i].loaded = 0;
        } else {
            bank->events[i].loaded = 1;
        }
    }
    state = STATE_FREE_BLOCKS;
}

// BankLoader::FreeEmptyBlocks: frees the blocks that the renderer has a copy of
void BankLoader::FreeEmptyBlocks()
{
    for (long i = 0; i < bank->header->block_count; i++) {
        if (IsDefaultBlock(bank->blocks[i].kind)) {
            FreeBlock(bank->blocks[i].data, bank->blocks[i].kind);
            bank->blocks[i].data = 0;
        }
    }
    state = STATE_LOADED;
}

// BankLoader::Finish: frees what only the load needed
void BankLoader::Finish()
{
    if (read_blocks[0].memory) {
        SND_fn_vFreeSnd(read_blocks[0].memory);
        read_blocks[0].memory = 0;
    }
    if (read_blocks[1].memory) {
        SND_fn_vFreeSnd(read_blocks[1].memory);
        read_blocks[1].memory = 0;
    }
    if (resource_disks) {
        SND_fn_vFreeSnd(resource_disks);
        resource_disks = 0;
    }
    if (stream != SOUND_STREAM_INVALID) {
        SND_fn_vDestroyStreamAsyncSnd(stream);
        stream = SOUND_STREAM_INVALID;
    }
    bank = 0;
}

// BankLoader::CleanUpStream: closes the file of a bank that failed to load
void BankLoader::CleanUpStream()
{
    if (stream != SOUND_STREAM_INVALID) {
        if (!is_read_done) {
            SND_fn_vAbortLastStreamAsyncSnd(stream);
        }
        SND_fn_vDestroyStreamAsyncSnd(stream);
        stream = SOUND_STREAM_INVALID;
    }
    cleanup_step = CLEANUP_TRANSFER;
}

// BankLoader::CleanUpTransfer: waits for the end of a transfer
void BankLoader::CleanUpTransfer()
{
    if (!is_transfer_done) {
        if (UpdateTransfer(transfer) != TRANSFER_PENDING) {
            is_transfer_done = 1;
        }
    }
    if (is_transfer_done) {
        cleanup_step = bank ? CLEANUP_EVENTS : CLEANUP_MEMORY;
    }
}

// BankLoader::CleanUpEvents: marks the events as not loaded
void BankLoader::CleanUpEvents()
{
    if (bank && bank->header) {
        if (bank->events) {
            for (long i = 0; i < bank->header->event_count; i++) {
                bank->events[i].loaded = 0;
            }
        }
    }
    cleanup_step = CLEANUP_RESOURCES;
}

// BankLoader::CleanUpResources: unloads one resource
void BankLoader::CleanUpResources()
{
    if (bank->resources) {
        if (unloaded_resource_index < resource_index) {
            SND_fn_vUnLoadResBinarySnd(&bank->resources[unloaded_resource_index]);
            unloaded_resource_index++;
        } else {
            SND_fn_vFreeSnd(bank->resources);
            bank->resources = 0;
        }
    } else {
        cleanup_step = CLEANUP_BLOCKS;
    }
}

// BankLoader::CleanUpBlocks: frees one block
void BankLoader::CleanUpBlocks()
{
    if (bank->blocks) {
        if (unloaded_block_index < block_index) {
            if (bank->blocks[unloaded_block_index].data) {
                FreeBlock(bank->blocks[unloaded_block_index].data,
                          bank->blocks[unloaded_block_index].kind);
                bank->blocks[unloaded_block_index].data = 0;
            }
            unloaded_block_index++;
        } else {
            SND_fn_vFreeSnd(bank->blocks);
            bank->blocks = 0;
        }
    } else {
        cleanup_step = CLEANUP_MEMORY;
    }
}

// BankLoader::CleanUpMemory: frees the rest of a bank that failed to load
void BankLoader::CleanUpMemory()
{
    if (read_blocks[0].memory) {
        SND_fn_vFreeSnd(read_blocks[0].memory);
        read_blocks[0].memory = 0;
    }
    if (read_blocks[1].memory) {
        SND_fn_vFreeSnd(read_blocks[1].memory);
        read_blocks[1].memory = 0;
    }
    if (resource_disks) {
        SND_fn_vFreeSnd(resource_disks);
        resource_disks = 0;
    }
    if (header) {
        SND_fn_vFreeSnd(header);
        header = 0;
        bank->header = 0;
    }
    if (bank) {
        if (bank->data) {
            SND_fn_vFreeSnd(bank->data);
            bank->data = 0;
        }
        bank = 0;
    }
    block_index = 0;
    resource_index = 0;
    unk_68 = 0;
    cleanup_step = CLEANUP_MEMORY + 1;
    state = STATE_CLEANED_UP;
}

// BankLoader: starts without a bank
BankLoader::BankLoader()
{
    Reset(1);
}

// BankLoader::LoadResources: loads one resource
void BankLoader::LoadResources()
{
    long index;

    if (bank->header->resource_count == 0) {
        state = STATE_INIT_EVENTS;
        InitEvents();
    }
    if (resource_load != NO_LOAD) {
        if (UpdateResourceLoad(resource_load) == TRANSFER_PENDING) {
            return;
        }
        resource_load = NO_LOAD;
        return;
    }
    index = resource_index;
    if (index < bank->header->resource_count) {
        unsigned char *data = 0;

        if (resource_disks[index].block.eType == 1 || resource_disks[index].block.eType == 6) {
            if (!GetDiskResourceSize(&resource_disks[index].block)) {
                long kind = GetBlockKind(&resource_disks[index].block);

                for (long i = 0; i < bank->header->block_count; i++) {
                    if (kind == bank->blocks[i].kind) {
                        data = bank->blocks[i].data;
                        break;
                    }
                }
            }
        }
        resource_load = StartResourceLoad(&resource_disks[index].block,
                                          &bank->resources[index], data, bank->data);
        if (resource_load != NO_LOAD) {
            if (UpdateResourceLoad(resource_load) != TRANSFER_PENDING) {
                resource_load = NO_LOAD;
            }
        }
        resource_index++;
    } else {
        state = STATE_INIT_EVENTS;
    }
}

// BankLoader::CleanUp: frees what a bank that failed to load has, step by step
void BankLoader::CleanUp()
{
    if (cleanup_step == CLEANUP_NONE) {
        cleanup_step = CLEANUP_STREAM;
    }
    switch (cleanup_step) {
    case CLEANUP_STREAM:
        CleanUpStream();
        break;
    case CLEANUP_TRANSFER:
        CleanUpTransfer();
        break;
    case CLEANUP_EVENTS:
        CleanUpEvents();
        break;
    case CLEANUP_RESOURCES:
        CleanUpResources();
        break;
    case CLEANUP_BLOCKS:
        CleanUpBlocks();
        break;
    case CLEANUP_MEMORY:
        CleanUpMemory();
        break;
    default:
        state = STATE_CLEANED_UP;
        bank = 0;
        break;
    }
}

// BankLoader::StartBlock: gives the next block its memory
void BankLoader::StartBlock()
{
    char message[0x400];

    if (block_index == 0) {
        unsigned long size = 0;

        for (long i = 0; i < bank->header->block_count; i++) {
            size += bank->blocks[i].size;
        }
        SND_fn_vStartStreamAsyncSnd(stream, file_offset, size);
    }
    long index = block_index;
    read_blocks[0].size = 0;
    read_blocks[1].size = 0;
    block_read_size = 0;
    block_transferred_size = 0;
    read_block = 0;
    transfer_block = NO_READ_BLOCK;
    if (index < bank->header->block_count) {
        block_size = bank->blocks[index].size;
        block_transferred_size = 0;
        bank->blocks[index].data = (unsigned char *)AllocateBlock(
            block_size, (long)&bank->header->unk_14, bank->blocks[index].kind);
        if (!bank->blocks[index].data) {
            sprintf(message, "Problem while Allocating memory for Bank %s.", bank->name);
            SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError, message, ERROR_LEVEL);
            state = STATE_FAILED;
            return;
        }
        block_index++;
        state = STATE_CONTINUE_BLOCK;
    } else {
        state = STATE_LOAD_RESOURCES;
        LoadResources();
    }
}

// BankLoader::WaitBlock: waits for a part of a block
void BankLoader::WaitBlock()
{
    if (read_block != NO_READ_BLOCK) {
        UpdateBlockRead();
        if (state == STATE_FAILED) {
            return;
        }
    }
    if (transfer_block != NO_READ_BLOCK) {
        UpdateBlockTransfer();
        if (state == STATE_FAILED) {
            return;
        }
    }
    if (is_read_done && is_transfer_done) {
        if (read_block == NO_READ_BLOCK && transfer_block == NO_READ_BLOCK) {
            state = STATE_START_BLOCK;
            StartBlock();
        } else {
            state = STATE_CONTINUE_BLOCK;
        }
    }
}

// BankLoader::WaitBlockList: waits for the list of the blocks
void BankLoader::WaitBlockList()
{
    UpdateRead();
    if (state != STATE_FAILED && is_read_done) {
        state = STATE_START_BLOCK;
        if (bank->keeps_copy) {
            SND_fn_vMemCopySnd(bank->block_copy, bank->blocks,
                               bank->header->block_count * sizeof(BankBlock));
        }
        StartBlock();
    }
}

// BankLoader::ContinueBlock: starts the read and the transfer of the next parts
void BankLoader::ContinueBlock()
{
    if (read_block != NO_READ_BLOCK) {
        StartBlockRead();
        if (state == STATE_FAILED) {
            return;
        }
    }
    if (transfer_block != NO_READ_BLOCK) {
        StartBlockTransfer();
        if (state == STATE_FAILED) {
            return;
        }
    }
    state = STATE_WAIT_BLOCK;
    WaitBlock();
}

// BankLoader::ReadBlockList: asks for the list of the blocks
void BankLoader::ReadBlockList()
{
    long count = bank->header->block_count;

    if (count > 0) {
        unsigned long size = count * sizeof(BankBlock);

        bank->blocks = (BankBlock *)SND_fn_pvMallocSnd(size);
        if (!bank->blocks) {
            ALLOCATION_ERROR();
            state = STATE_FAILED;
            return;
        }
        SND_fn_vMemsetSnd(bank->blocks, 0, size);
        if (bank->keeps_copy) {
            if (!bank->block_copy) {
                bank->block_copy = (BankBlock *)SND_fn_pvMallocSnd(size);
                if (!bank->block_copy) {
                    ALLOCATION_ERROR();
                    state = STATE_FAILED;
                    return;
                }
            }
            SND_fn_vMemsetSnd(bank->block_copy, 0, size);
        }
        read_target = (unsigned char *)bank->blocks;
        read_position = read_target;
        read_size = size;
        is_read_done = 0;
        state = STATE_WAIT_BLOCK_LIST;
        WaitBlockList();
    } else {
        state = STATE_START_BLOCK;
        StartBlock();
    }
}

// BankLoader::WaitData: waits for the data of the events and the resources
void BankLoader::WaitData()
{
    UpdateRead();
    if (state != STATE_FAILED && is_read_done) {
        state = STATE_READ_BLOCK_LIST;
        if (bank->keeps_copy) {
            SND_fn_vMemCopySnd(bank->data_copy, bank->data, bank->header->data_size);
        }
        ReadBlockList();
    }
}

// BankLoader::ReadData: asks for the data of the events and the resources
void BankLoader::ReadData()
{
    long size = bank->header->data_size;

    if (size > 0) {
        bank->data = (unsigned char *)SND_fn_pvMallocSnd(size);
        if (!bank->data) {
            ALLOCATION_ERROR();
            state = STATE_FAILED;
            return;
        }
        if (bank->keeps_copy && !bank->data_copy) {
            bank->data_copy = (unsigned char *)SND_fn_pvMallocSnd(size);
            if (!bank->data_copy) {
                ALLOCATION_ERROR();
                state = STATE_FAILED;
                return;
            }
        }
        read_target = bank->data;
        read_position = read_target;
        read_size = size;
        is_read_done = 0;
        state = STATE_WAIT_DATA;
        WaitData();
    } else {
        state = STATE_READ_BLOCK_LIST;
        ReadBlockList();
    }
}

// BankLoader::WaitResources: waits for the descriptions of the resources
void BankLoader::WaitResources()
{
    UpdateRead();
    if (state != STATE_FAILED && is_read_done) {
        state = STATE_READ_DATA;
        if (bank->keeps_copy) {
            SND_fn_vMemCopySnd(bank->resource_copy, resource_disks,
                               bank->header->resource_count * sizeof(ResourceDisk));
        }
        ReadData();
    }
}

// BankLoader::ReadResources: asks for the descriptions of the resources
void BankLoader::ReadResources()
{
    long count = bank->header->resource_count;

    if (count > 0) {
        unsigned long size;

        bank->resources =
            (tdstBlockResourceMem *)SND_fn_pvMallocSnd(count * sizeof(tdstBlockResourceMem));
        if (!bank->resources) {
            ALLOCATION_ERROR();
            state = STATE_FAILED;
            return;
        }
        for (long i = 0; i < bank->header->resource_count; i++) {
            bank->resources[i].bIsLoaded = 0;
        }
        size = bank->header->resource_count * sizeof(ResourceDisk);
        resource_disks = (ResourceDisk *)SND_fn_pvMallocSnd(size);
        if (!resource_disks) {
            read_size = 0;
            ALLOCATION_ERROR();
            state = STATE_FAILED;
            return;
        }
        if (bank->keeps_copy && !bank->resource_copy) {
            bank->resource_copy = (ResourceDisk *)SND_fn_pvMallocSnd(size);
            if (!bank->resource_copy) {
                read_size = 0;
                ALLOCATION_ERROR();
                state = STATE_FAILED;
                return;
            }
        }
        read_target = (unsigned char *)resource_disks;
        read_position = read_target;
        read_size = size;
        is_read_done = 0;
        state = STATE_WAIT_RESOURCES;
        WaitResources();
    } else {
        state = STATE_READ_DATA;
        ReadData();
    }
}

// BankLoader::WaitEvents: waits for the events
void BankLoader::WaitEvents()
{
    UpdateRead();
    if (state != STATE_FAILED && is_read_done) {
        state = STATE_READ_RESOURCES;
        if (bank->keeps_copy) {
            SND_fn_vMemCopySnd(bank->event_copy, bank->events,
                               bank->header->event_count * sizeof(SoundEvent));
        }
        ReadResources();
    }
}

// BankLoader::ReadEvents: asks for the events and announces the rest of the bank's head
void BankLoader::ReadEvents()
{
    unsigned long event_size = bank->header->event_count * sizeof(SoundEvent);
    unsigned long resource_size = bank->header->resource_count * sizeof(ResourceDisk);
    unsigned long data_size = bank->header->data_size;
    unsigned long block_list_size = bank->header->block_count * sizeof(BankBlock);

    if (!bank->events) {
        bank->events = (SoundEvent *)SND_fn_pvMallocSnd(event_size);
        if (!bank->events) {
            ALLOCATION_ERROR();
            state = STATE_FAILED;
            return;
        }
    }
    if (bank->keeps_copy && !bank->event_copy) {
        bank->event_copy = (SoundEvent *)SND_fn_pvMallocSnd(event_size);
        if (!bank->event_copy) {
            ALLOCATION_ERROR();
            state = STATE_FAILED;
            return;
        }
    }
    read_target = (unsigned char *)bank->events;
    read_position = read_target;
    read_size = event_size;
    is_read_done = 0;
    SND_fn_vStartStreamAsyncSnd(stream, file_offset,
                                block_list_size + data_size + resource_size + event_size);
    state = STATE_WAIT_EVENTS;
    WaitEvents();
}

// BankLoader::CheckHeader: refuses a bank of another version
void BankLoader::CheckHeader()
{
    char message[0x400];
    int major;
    int minor;
    int build;

    GetEngineVersion(&major, &minor, &build);
    if (header->version != (major << 16) + minor) {
        sprintf(message, "The version of the bank %s is incorrect.", bank->name);
        SND_fn_vDisplayErrorEx(E_uwSndObsoletDataFormat, message, ERROR_LEVEL);
        state = STATE_FAILED;
    } else {
        bank->header = header;
        state = STATE_READ_EVENTS;
        ReadEvents();
    }
}

// BankLoader::WaitHeader: waits for the header of the file
void BankLoader::WaitHeader()
{
    UpdateRead();
    if (state != STATE_FAILED && is_read_done) {
        state = STATE_CHECK_HEADER;
        CheckHeader();
    }
}

// BankLoader::ReadHeader: asks for the header of the file
void BankLoader::ReadHeader()
{
    header = (BankHeader *)SND_fn_pvMallocSnd(sizeof(BankHeader));
    if (!header) {
        ALLOCATION_ERROR();
        state = STATE_FAILED;
        return;
    }
    read_size = sizeof(BankHeader);
    read_target = (unsigned char *)header;
    read_position = read_target;
    is_read_done = 0;
    SND_fn_vStartStreamAsyncSnd(stream, file_offset, sizeof(BankHeader));
    state = STATE_WAIT_HEADER;
    WaitHeader();
}

// BankLoader::Update: does the next step of the load
void BankLoader::Update()
{
    if (is_idle) {
        return;
    }
    switch (state) {
    case STATE_START:
        Begin();
        break;
    case STATE_OPEN_FILE:
        OpenFile();
        break;
    case STATE_READ_HEADER:
        ReadHeader();
        break;
    case STATE_WAIT_HEADER:
        WaitHeader();
        break;
    case STATE_CHECK_HEADER:
        CheckHeader();
        break;
    case STATE_READ_EVENTS:
        ReadEvents();
        break;
    case STATE_WAIT_EVENTS:
        WaitEvents();
        break;
    case STATE_READ_RESOURCES:
        ReadResources();
        break;
    case STATE_WAIT_RESOURCES:
        WaitResources();
        break;
    case STATE_READ_DATA:
        ReadData();
        break;
    case STATE_WAIT_DATA:
        WaitData();
        break;
    case STATE_READ_BLOCK_LIST:
        ReadBlockList();
        break;
    case STATE_WAIT_BLOCK_LIST:
        WaitBlockList();
        break;
    case STATE_START_BLOCK:
        StartBlock();
        break;
    case STATE_CONTINUE_BLOCK:
        ContinueBlock();
        break;
    case STATE_WAIT_BLOCK:
        WaitBlock();
        break;
    case STATE_LOAD_RESOURCES:
        LoadResources();
        break;
    case STATE_INIT_EVENTS:
        InitEvents();
        break;
    case STATE_FREE_BLOCKS:
        FreeEmptyBlocks();
        break;
    case STATE_FAILED:
        CleanUp();
        break;
    }
    if (state == STATE_LOADED) {
        Finish();
    }
}

// BankLoader::~BankLoader: gives up the load in progress
BankLoader::~BankLoader()
{
    Abort();
    while (GetStatus() != LOADER_IDLE) {
        Update();
    }
    if (read_blocks[0].memory) {
        SND_fn_vFreeSnd(read_blocks[0].memory);
        read_blocks[0].memory = 0;
    }
    if (read_blocks[1].memory) {
        SND_fn_vFreeSnd(read_blocks[1].memory);
        read_blocks[1].memory = 0;
    }
}

// BankUnloader::operator new: takes the memory from the sound library
void *BankUnloader::operator new(unsigned int size)
{
    return SND_fn_pvMallocSnd(size);
}

// BankUnloader::operator delete: gives the memory back to the sound library
void BankUnloader::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// BankUnloader::~BankUnloader: does nothing
BankUnloader::~BankUnloader()
{
}

// BankUnloader::Reset: forgets the bank
void BankUnloader::Reset()
{
    is_idle = 1;
    bank = 0;
    block_index = 0;
    resource_index = 0;
    state = STATE_START;
}

// BankUnloader::Start: begins to unload a bank
void BankUnloader::Start(SoundBank *new_bank)
{
    block_index = 0;
    resource_index = 0;
    state = STATE_START;
    is_idle = 0;
    bank = new_bank;
}

// BankUnloader::IsIdle: whether no bank is being unloaded
int BankUnloader::IsIdle()
{
    return is_idle;
}

// BankUnloader::GetStatus: how far the work is; it tells the end only once
LoaderStatus BankUnloader::GetStatus()
{
    if (is_idle) {
        return LOADER_IDLE;
    }
    if (state != STATE_DONE) {
        return LOADER_BUSY;
    }
    is_idle = 1;
    return LOADER_FAILED;
}

// BankUnloader::Begin: marks the bank as not loaded
void BankUnloader::Begin()
{
    bank->is_loaded = 0;
    state = STATE_STOP_SOUNDS;
}

// BankUnloader::StopSounds: stops the sounds that use the bank
void BankUnloader::StopSounds()
{
    long i;

    for (i = 0; i < bank->header->event_count; i++) {
        StopUnloadedEvent(&bank->events[i]);
        bank->events[i].loaded = 0;
    }
    for (i = 0; i < bank->header->resource_count; i++) {
        SND_fn_vStopBeforeUnLoadResSnd(&bank->resources[i]);
    }
    SynchronizeSound();
    state = STATE_FREE_RESOURCES;
}

// BankUnloader::FreeResources: unloads one resource and, after the last, frees their memory
void BankUnloader::FreeResources()
{
    if (resource_index < bank->header->resource_count) {
        SND_fn_vUnLoadResBinarySnd(&bank->resources[resource_index]);
        resource_index++;
        return;
    }
    if (bank->resources) {
        SND_fn_vFreeSnd(bank->resources);
        bank->resources = 0;
    }
    if (bank->data) {
        SND_fn_vFreeSnd(bank->data);
        bank->data = 0;
    }
    if (bank->keeps_copy) {
        if (bank->resource_copy) {
            SND_fn_vFreeSnd(bank->resource_copy);
            bank->resource_copy = 0;
        }
        if (bank->data_copy) {
            SND_fn_vFreeSnd(bank->data_copy);
            bank->data_copy = 0;
        }
        if (bank->block_copy) {
            SND_fn_vFreeSnd(bank->block_copy);
            bank->block_copy = 0;
        }
    }
    state = STATE_FREE_BLOCKS;
}

// BankUnloader::FreeBlocks: frees one block
void BankUnloader::FreeBlocks()
{
    if (block_index < bank->header->block_count) {
        if (!IsDefaultBlock(bank->blocks[block_index].kind)) {
            FreeBlock(bank->blocks[block_index].data, bank->blocks[block_index].kind);
        }
        block_index++;
    } else {
        if (bank->blocks) {
            SND_fn_vFreeSnd(bank->blocks);
            bank->blocks = 0;
        }
        state = STATE_DONE;
    }
}

// BankUnloader::Finish: frees the header of the bank
void BankUnloader::Finish()
{
    if (bank->header) {
        SND_fn_vFreeSnd(bank->header);
        bank->header = 0;
    }
    bank = 0;
}

// BankUnloader: starts without a bank
BankUnloader::BankUnloader()
{
    is_idle = 1;
    bank = 0;
    block_index = 0;
    resource_index = 0;
    state = STATE_START;
}

// BankUnloader::Update: does the next step of the work
void BankUnloader::Update()
{
    if (is_idle) {
        return;
    }
    switch (state) {
    case STATE_START:
        Begin();
        break;
    case STATE_STOP_SOUNDS:
        StopSounds();
        break;
    case STATE_FREE_RESOURCES:
        FreeResources();
        break;
    case STATE_FREE_BLOCKS:
        FreeBlocks();
        break;
    }
    if (state == STATE_DONE) {
        Finish();
    }
}
