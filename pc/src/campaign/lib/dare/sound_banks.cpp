// sound_banks.cpp -- the sound banks of a project and the sets that they form

#include "sound_banks.h"
#include "resource_load.h"
#include "sound_bank_loader.h"
#include "sound_project.h"

#include <stdio.h>

// The words "bank", "BankSet" and "sound bank handle" are from messages of the program. All other
// names are invented unless they are exports.

#define ERROR_LEVEL 3

enum BankOperation { OPERATION_LOAD = 0, OPERATION_UNLOAD = 1 };
enum BankRequestMode { REQUEST_START = 0, REQUEST_QUEUE = 1 };
enum BankMode { BANKS_ALONE = 1, BANKS_IN_SETS = 2 };

enum BankLoadStatus {
    BANK_LOAD_INVALID,
    BANK_LOAD_FAILED,
    BANK_LOAD_PENDING,
    BANK_LOAD_DONE
};
enum BankUnloadStatus { BANK_UNLOAD_INVALID, BANK_UNLOAD_PENDING, BANK_UNLOAD_DONE };

// FindBankSet: the bank set with a name
static BankDescriptor *FindBankSet(const char *name)
{
    BankDescriptor *set = GBankSets.items;

    for (long i = 0; i < GBankSets.count; i++, set++) {
        if (SND_fn_lStriCmp(name, set->name) == 0) {
            return set;
        }
    }
    return 0;
}

// FreeBankSets: forgets the bank sets of the project
void FreeBankSets()
{
    if (GBankSets.items) {
        SND_fn_vFreeSnd(GBankSets.items);
    }
    GBankSets.items = 0;
    GBankSets.count = 0;
}

// ProcessBankLoad: does the next step of a load and tells whether the request is done
static int ProcessBankLoad(BankRequest *request)
{
    SoundBank *bank = request->bank;

    switch (GBankLoader->GetStatus()) {
    case LOADER_IDLE:
        GBankLoader->Start(request->bank);
        bank->state = BANK_LOADING;
    case LOADER_BUSY:
        GBankLoader->Update();
        return 0;
    case LOADER_DONE:
        bank->state = BANK_LOADED;
        bank->is_loaded = 1;
        ResolveNamedResources();
        return 1;
    case LOADER_FAILED:
        switch (bank->state) {
        case BANK_RELOAD_REQUESTED:
            bank->state = BANK_LOAD_REQUESTED;
            break;
        case BANK_UNLOADING:
            bank->state = BANK_UNLOADED;
            break;
        case BANK_LOADING:
            bank->state = BANK_LOAD_ABORTED;
            break;
        }
        break;
    }
    return 1;
}

// ProcessBankUnload: does the next step of an unload and tells whether the request is done
static int ProcessBankUnload(BankRequest *request)
{
    SoundBank *bank = request->bank;

    switch (GBankUnloader->GetStatus()) {
    case LOADER_IDLE:
        GBankUnloader->Start(request->bank);
        bank->state = BANK_UNLOADING;
    case LOADER_BUSY:
        GBankUnloader->Update();
        return 0;
    case LOADER_FAILED:
        switch (bank->state) {
        case BANK_RELOAD_REQUESTED:
            bank->state = BANK_LOAD_REQUESTED;
            break;
        case BANK_UNLOADING:
            bank->state = BANK_UNLOADED;
            break;
        }
        bank->is_loaded = 0;
        ResolveNamedResources();
        break;
    }
    return 1;
}

// GetBankLoadStatus: how far the load of a bank is
static BankLoadStatus GetBankLoadStatus(SoundBank *bank)
{
    BankLoadStatus status;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 443);
    if (bank) {
        switch (bank->state) {
        case BANK_LOAD_REQUESTED:
        case BANK_LOADING:
        case BANK_RELOAD_REQUESTED:
            status = BANK_LOAD_PENDING;
            break;
        case BANK_LOADED:
            status = BANK_LOAD_DONE;
            break;
        case BANK_LOAD_ABORTED:
            status = BANK_LOAD_FAILED;
            break;
        default:
            SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid load status.");
            status = BANK_LOAD_INVALID;
            break;
        }
        SND_fn_vQuitCriticalSectionThreadSnd();
        return status;
    }
    SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid sound bank handle.");
    SND_fn_vQuitCriticalSectionThreadSnd();
    return BANK_LOAD_INVALID;
}

// GetBankUnloadStatus: how far the unload of a bank is
static BankUnloadStatus GetBankUnloadStatus(SoundBank *bank)
{
    BankUnloadStatus status;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 564);
    if (bank) {
        switch (bank->state) {
        case BANK_UNLOAD_REQUESTED:
        case BANK_UNLOADING:
            status = BANK_UNLOAD_PENDING;
            break;
        case BANK_UNLOADED:
            status = BANK_UNLOAD_DONE;
            break;
        default:
            SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid load status.");
            status = BANK_UNLOAD_INVALID;
            break;
        }
        SND_fn_vQuitCriticalSectionThreadSnd();
        return status;
    }
    SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid sound bank handle.");
    SND_fn_vQuitCriticalSectionThreadSnd();
    return BANK_UNLOAD_INVALID;
}

// ApplySetRequest: gives a bank set the state that a request asks for
static int ApplySetRequest(BankSetRequest *request)
{
    BankDescriptor *set = request->set;

    switch (request->operation) {
    case OPERATION_LOAD:
        switch (set->state) {
        case BANK_SET_LOADING:
        case BANK_SET_LOADED:
            SND_fn_vDisplayError(E_uwSndGenericWarning,
                                 "Warning: BankSet already loaded or is being loaded.");
            break;
        case BANK_SET_LOAD_FAILED:
        case BANK_SET_UNLOADING:
        case BANK_SET_UNLOADED:
            set->state = BANK_SET_LOADING;
            return 1;
        }
        break;
    case OPERATION_UNLOAD:
        switch (set->state) {
        case BANK_SET_UNLOADING:
        case BANK_SET_UNLOADED:
            SND_fn_vDisplayError(E_uwSndGenericWarning, "BankSet not loaded.");
            break;
        case BANK_SET_LOADING:
        case BANK_SET_LOADED:
        case BANK_SET_LOAD_FAILED:
            set->state = BANK_SET_UNLOADING;
            return 1;
        }
        break;
    }
    return 0;
}

// GetSetLoadStatus: how far the load of a bank set is
static BankLoadStatus GetSetLoadStatus(BankDescriptor *set)
{
    BankLoadStatus status;
    char message[0x400];

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 930);
    if (set) {
        switch (set->state) {
        case BANK_SET_LOADING:
            status = BANK_LOAD_PENDING;
            break;
        case BANK_SET_LOADED:
            status = BANK_LOAD_DONE;
            break;
        case BANK_SET_LOAD_FAILED:
            status = BANK_LOAD_FAILED;
            break;
        default:
            sprintf(message, "Invalid load status for BankSet %s.", set->name);
            SND_fn_vDisplayError(E_uwSndGenericWarning, message);
            status = BANK_LOAD_INVALID;
            break;
        }
        SND_fn_vQuitCriticalSectionThreadSnd();
        return status;
    }
    SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid sound bank handle.");
    SND_fn_vQuitCriticalSectionThreadSnd();
    return BANK_LOAD_INVALID;
}

// UpdateSetUnload: whether every bank of a set is unloaded
int UpdateSetUnload(BankDescriptor *set)
{
    int is_done = 1;
    BankFile *file = set->files;

    for (long i = 0; i < set->file_count; i++, file++) {
        if (!is_done) {
            break;
        }
        if (file->unloading) {
            switch (GetBankUnloadStatus(file->unloading)) {
            case BANK_UNLOAD_PENDING:
                is_done = 0;
                break;
            case BANK_UNLOAD_DONE:
                file->unloading = 0;
                break;
            }
        }
    }
    if (is_done) {
        set->state = BANK_SET_UNLOADED;
    }
    return is_done;
}

// GetSetUnloadStatus: how far the unload of a bank set is
static BankUnloadStatus GetSetUnloadStatus(BankDescriptor *set)
{
    BankUnloadStatus status;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 1157);
    if (set) {
        switch (set->state) {
        case BANK_SET_UNLOADING:
            status = BANK_UNLOAD_PENDING;
            break;
        case BANK_SET_UNLOADED:
            status = BANK_UNLOAD_DONE;
            break;
        default:
            SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid load status.");
            status = BANK_UNLOAD_INVALID;
            break;
        }
        SND_fn_vQuitCriticalSectionThreadSnd();
        return status;
    }
    SND_fn_vDisplayError(E_uwSndGenericWarning, "Invalid sound bank handle.");
    SND_fn_vQuitCriticalSectionThreadSnd();
    return BANK_UNLOAD_INVALID;
}

// FindBankEvent: finds an event by its id in a list that the id sorts
static SoundEvent *FindBankEvent(SoundEvent *events, unsigned long count, unsigned long id)
{
    unsigned long low = 0;
    unsigned long high = count - 1;

    if (id < events[0].id || id > events[high].id) {
        return 0;
    }
    while (low < high) {
        unsigned long middle = (low + high) / 2;

        if (events[middle].id == id) {
            return &events[middle];
        }
        if (events[middle].id < id) {
            low = middle + 1;
        } else {
            high = middle;
        }
    }
    return events[low].id == id ? &events[low] : 0;
}

// FreeBankDescriptors: forgets the bank sets of the project
void FreeBankDescriptors()
{
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 1609);
    FreeBankSets();
    SND_fn_vQuitCriticalSectionThreadSnd();
}

// SetBankDescriptors: keeps a copy of the bank sets of the project
void SetBankDescriptors(const BankDescriptorList *list)
{
    unsigned char *memory = 0;
    long size = 0;
    long count;
    long i;
    BankDescriptor *source;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 1629);
    FreeBankSets();
    count = list->count;
    source = list->items;
    for (i = 0; i < count; i++, source++) {
        size += source->file_count * sizeof(BankFile) + sizeof(BankDescriptor);
    }
    if (size) {
        memory = (unsigned char *)SND_fn_pvMallocSnd(size);
    }
    if (!memory) {
        count = 0;
    }
    GBankSets.items = (BankDescriptor *)memory;
    GBankSets.count = count;
    if (count) {
        BankDescriptor *target = GBankSets.items;

        source = list->items;
        memory += count * sizeof(BankDescriptor);
        SND_fn_vMemCopySnd(GBankSets.items, list->items, count * sizeof(BankDescriptor));
        for (i = 0; i < GBankSets.count; i++, target++, source++) {
            target->files = (BankFile *)memory;
            target->file_count = source->file_count;
            target->state = BANK_SET_UNLOADED;
            memory += source->file_count * sizeof(BankFile);
            if (source->file_count) {
                SND_fn_vMemCopySnd(target->files, source->files,
                                   source->file_count * sizeof(BankFile));
            }
            for (long j = 0; j < target->file_count; j++) {
                target->files[j].loading = 0;
                target->files[j].unloading = 0;
            }
        }
    }
    GBankMode = GBankSets.count ? BANKS_IN_SETS : BANKS_ALONE;
    SND_fn_vQuitCriticalSectionThreadSnd();
}

// HasBankSet: whether the project has a bank set with a name
int HasBankSet(const char *name)
{
    BankDescriptor *set;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 1772);
    set = FindBankSet(name);
    SND_fn_vQuitCriticalSectionThreadSnd();
    return set != 0;
}

// GetBankLoadState: how far the load of a bank is
BankLoadStatus __stdcall GetBankLoadState(SoundBank *bank)
{
    return GetBankLoadStatus(bank);
}

// GetBankUnloadState: how far the unload of a bank is
BankUnloadStatus __stdcall GetBankUnloadState(SoundBank *bank)
{
    return GetBankUnloadStatus(bank);
}

// GetSetLoadState: how far the load of a bank set is
BankLoadStatus __stdcall GetSetLoadState(BankDescriptor *set)
{
    return GetSetLoadStatus(set);
}

// GetSetUnloadState: how far the unload of a bank set is
BankUnloadStatus __stdcall GetSetUnloadState(BankDescriptor *set)
{
    return GetSetUnloadStatus(set);
}

// SND_fn_hGetSoundEventHandleFromEditorId_Bank: finds an event in the loaded banks
extern "C" SND_tdstBlockEvent *__cdecl SND_fn_hGetSoundEventHandleFromEditorId_Bank(
    unsigned long ulEdId)
{
    BankList::Node *position = GBanks.GetFirst();

    while (position) {
        SoundBank *bank = GBanks.GetNext(position);

        if (bank->is_loaded) {
            SoundEvent *event = FindBankEvent(bank->events, bank->header->event_count, ulEdId);

            if (event) {
                return (SND_tdstBlockEvent *)event;
            }
        }
    }
    return 0;
}

// GetBankEventCount: the number of events of the loaded banks
long GetBankEventCount()
{
    long count = 0;
    BankList::Node *position = GBanks.GetFirst();

    while (position) {
        SoundBank *bank = GBanks.GetNext(position);

        if (bank->is_loaded) {
            count += bank->header->event_count;
        }
    }
    return count;
}

// GetBankEventIds: the ids of the events of the loaded banks
int __stdcall GetBankEventIds(unsigned long *ids, unsigned long size)
{
    BankList::Node *position = GBanks.GetFirst();
    unsigned long count = 0;
    unsigned long *id = ids;

    while (position) {
        SoundBank *bank = GBanks.GetNext(position);

        if (bank->is_loaded) {
            count += bank->header->event_count;
            if (count > size) {
                SND_fn_vDisplayError(E_uwSndGenericWarning,
                                     "Cannot get whole list of events (array is too short).");
                return 0;
            }
            for (unsigned long i = 0; i < bank->header->event_count; i++) {
                *id++ = bank->events[i].id;
            }
        }
    }
    return 1;
}

// HasBankRequests: whether a bank or a bank set is on its way
int HasBankRequests()
{
    int result;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 2043);
    result = 0;
    switch (GBankMode) {
    case BANKS_ALONE:
        result = GBankRequests.GetCount() != 0;
        break;
    case BANKS_IN_SETS:
        result = GActiveBankSets.GetCount() != 0;
        break;
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
    return result;
}

// GetBank: the bank with a name
static __forceinline SoundBank *GetBank(const char *name)
{
    BankList::Node *position = GBanks.GetFirst();

    while (position) {
        SoundBank *bank = GBanks.GetNext(position);

        if (SND_fn_lStriCmp(name, bank->name) == 0) {
            return bank;
        }
    }
    return 0;
}

// FindBank: the bank with a name, which it adds to the list on demand
SoundBank *FindBank(const char *name, int create)
{
    BankList::Node *position = GBanks.GetFirst();
    SoundBank *bank;

    while (position) {
        bank = GBanks.GetNext(position);
        if (SND_fn_lStriCmp(name, bank->name) == 0) {
            return bank;
        }
    }
    if (!create) {
        return 0;
    }
    bank = (SoundBank *)SND_fn_pvMallocSnd(sizeof(SoundBank));
    if (!bank) {
        SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError, "Problem while Allocating memory.",
                               ERROR_LEVEL);
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 0;
    }
    SND_fn_vStrncpy(bank->name, name, BANK_NAME_SIZE);
    bank->is_loaded = 0;
    bank->set_count = 0;
    bank->pending_count = 0;
    bank->state = BANK_UNLOADED;
    bank->header = 0;
    bank->data = 0;
    bank->resources = 0;
    bank->blocks = 0;
    bank->events = 0;
    bank->keeps_copy = 0;
    bank->block_copy = 0;
    bank->event_copy = 0;
    bank->data_copy = 0;
    bank->resource_copy = 0;
    GBanks.AddLast(bank);
    return bank;
}

// AddBankRequest: puts a request at the end of the queue
void AddBankRequest(BankRequest request)
{
    GBankRequests.AddLast(request);
}

// RemoveBankRequest: takes back a load or an unload that did not begin
static void RemoveBankRequest(long operation, SoundBank *bank)
{
    BankRequestList::Node *position = GBankRequests.GetFirst();

    while (position) {
        BankRequestList::Node *node = position;
        BankRequest request = GBankRequests.GetNext(position);

        if (request.bank == bank && request.operation == operation) {
            GBankRequests.Remove(node);
            if (operation == OPERATION_LOAD && bank->state == BANK_RELOAD_REQUESTED) {
                return;
            }
        }
    }
}

// RequestBankLoad: asks for a bank
SoundBank *RequestBankLoad(const char *name, int keeps_copy)
{
    SoundBank *bank;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 382);
    bank = FindBank(name, 1);
    if (!bank) {
        SND_fn_vDisplayErrorEx(E_uwSndGenericWarning, "Bank not found.", ERROR_LEVEL);
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 0;
    }
    bank->keeps_copy = keeps_copy;
    switch (bank->state) {
    case BANK_LOAD_REQUESTED:
    case BANK_LOADING:
    case BANK_LOADED:
    case BANK_RELOAD_REQUESTED:
        SND_fn_vDisplayError(E_uwSndGenericWarning,
                             "Warning: Bank is already loaded or is being loaded.");
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 0;
    case BANK_UNLOAD_REQUESTED:
        RemoveBankRequest(OPERATION_UNLOAD, bank);
        bank->state = BANK_LOADED;
        break;
    case BANK_UNLOADING:
        AddBankRequest(BankRequest(OPERATION_LOAD, bank));
        bank->state = BANK_RELOAD_REQUESTED;
        break;
    case BANK_LOAD_ABORTED:
    case BANK_UNLOADED:
        AddBankRequest(BankRequest(OPERATION_LOAD, bank));
        bank->state = BANK_LOAD_REQUESTED;
        break;
    default:
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 0;
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
    return bank;
}

// RequestBankUnload: gives a bank up
static SoundBank *RequestBankUnload(const char *name)
{
    SoundBank *bank;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 487);
    bank = GetBank(name);
    if (!bank) {
        SND_fn_vDisplayErrorEx(E_uwSndGenericWarning, "Invalid bank", ERROR_LEVEL);
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 0;
    }
    switch (bank->state) {
    case BANK_LOAD_ABORTED:
    case BANK_UNLOAD_REQUESTED:
    case BANK_UNLOADING:
    case BANK_UNLOADED:
        SND_fn_vDisplayError(E_uwSndGenericWarning,
                             "Warning: Bank is already unloaded or is being unloaded.");
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 0;
    case BANK_RELOAD_REQUESTED:
        RemoveBankRequest(OPERATION_LOAD, bank);
        bank->state = BANK_UNLOADING;
        break;
    case BANK_LOAD_REQUESTED:
        RemoveBankRequest(OPERATION_LOAD, bank);
        bank->state = BANK_UNLOADED;
        break;
    case BANK_LOADING:
        if (GBankLoader->GetBank()) {
            GBankLoader->Abort();
            bank->state = BANK_UNLOADING;
        } else {
            BankRequest request(OPERATION_LOAD, bank);

            ProcessBankLoad(&request);
            RemoveBankRequest(OPERATION_LOAD, bank);
            AddBankRequest(BankRequest(OPERATION_UNLOAD, bank));
            bank->state = BANK_UNLOAD_REQUESTED;
        }
        break;
    case BANK_LOADED:
        AddBankRequest(BankRequest(OPERATION_UNLOAD, bank));
        bank->state = BANK_UNLOAD_REQUESTED;
        break;
    default:
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 0;
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
    return bank;
}

// UpdateBankRequests: does the next step of the first request
void UpdateBankRequests()
{
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 605);
    if (GBankRequests.GetCount()) {
        BankRequest request = GBankRequests.GetAt(GBankRequests.GetFirst());
        int is_done = 0;

        switch (request.operation) {
        case OPERATION_LOAD:
            is_done = ProcessBankLoad(&request);
            break;
        case OPERATION_UNLOAD:
            is_done = ProcessBankUnload(&request);
            break;
        }
        if (is_done) {
            GBankRequests.RemoveFirst();
            UpdateBankRequests();
        }
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
}

// LoadBankNow: loads a bank and waits for it
int LoadBankNow(const char *name, int keeps_copy)
{
    SoundBank *bank = RequestBankLoad(name, keeps_copy);
    BankLoadStatus status;

    if (bank) {
        do {
            UpdateBankRequests();
            status = GetBankLoadStatus(bank);
        } while (status == BANK_LOAD_PENDING);
        if (status == BANK_LOAD_DONE) {
            return 1;
        }
    }
    return 0;
}

// UnloadBankNow: unloads a bank and waits for it
int UnloadBankNow(const char *name)
{
    SoundBank *bank = RequestBankUnload(name);
    BankUnloadStatus status;

    if (bank) {
        do {
            UpdateBankRequests();
            status = GetBankUnloadStatus(bank);
        } while (status == BANK_UNLOAD_PENDING);
        if (status == BANK_UNLOAD_DONE) {
            return 1;
        }
    }
    return 0;
}

#define LOAD_SET_ERROR() \
    SND_fn_vDisplayError(E_uwSndGenericWarning, "Error while loading a bank of a BankSet.")
#define UNLOAD_SET_ERROR() \
    SND_fn_vDisplayError(E_uwSndGenericWarning, "Error while unloading a bank of a BankSet.")

// UpdateSetRequests: carries out the requests for bank sets
void UpdateSetRequests()
{
    long i;

    if (GBankMode != BANKS_IN_SETS || !GBankSetRequests.GetCount()) {
        return;
    }
    BankSetRequestList::Node *position = GBankSetRequests.GetFirst();
    while (position) {
        BankSetRequestList::Node *node = position;
        BankSetRequest request = GBankSetRequests.GetNext(position);

        if (!ApplySetRequest(&request)) {
            GBankSetRequests.Remove(node);
        } else {
            BankFile *file = request.set->files;

            for (i = 0; i < request.set->file_count; i++, file++) {
                SoundBank *bank = FindBank(file->name, 1);

                if (!bank) {
                    LOAD_SET_ERROR();
                    return;
                }
                switch (request.operation) {
                case OPERATION_LOAD:
                    bank->pending_count++;
                    break;
                case OPERATION_UNLOAD:
                    bank->pending_count--;
                    break;
                }
            }
        }
    }
    while (GBankSetRequests.GetCount()) {
        BankDescriptor *set = GBankSetRequests.RemoveFirst().set;
        BankFile *file = set->files;

        for (i = 0; i < set->file_count; i++, file++) {
            SoundBank *bank = GetBank(file->name);

            if (bank->pending_count) {
                if (bank->pending_count < 0 && -bank->pending_count > (long)bank->set_count) {
                    bank->pending_count = -bank->set_count;
                }
                if ((long)bank->set_count < bank->pending_count) {
                    file->unloading = 0;
                    file->loading = RequestBankLoad(bank->name, 0);
                    if (!file->loading) {
                        LOAD_SET_ERROR();
                    }
                } else if (bank->set_count + bank->pending_count == 0) {
                    file->loading = 0;
                    file->unloading = RequestBankUnload(bank->name);
                    if (!file->unloading) {
                        UNLOAD_SET_ERROR();
                    }
                }
                bank->set_count += bank->pending_count;
                bank->pending_count = 0;
            }
        }
        if (!GActiveBankSets.Find(set)) {
            GActiveBankSets.AddLast(set);
        }
    }
}

// AddSetLoad: asks for a bank set
void AddSetLoad(BankDescriptor *set)
{
    BankSetRequest request;

    request.operation = OPERATION_LOAD;
    request.set = set;
    GBankSetRequests.AddLast(request);
}

// StartSetLoad: asks for a bank set and starts at once
void StartSetLoad(BankDescriptor *set)
{
    AddSetLoad(set);
    UpdateSetRequests();
}

// AddSetUnload: gives a bank set up
void AddSetUnload(BankDescriptor *set)
{
    BankSetRequest request;

    request.operation = OPERATION_UNLOAD;
    request.set = set;
    GBankSetRequests.AddLast(request);
}

// StartSetUnload: gives a bank set up and starts at once
static void StartSetUnload(BankDescriptor *set)
{
    AddSetUnload(set);
    UpdateSetRequests();
}

// RequestSetLoad: asks for a bank set by its name
static BankDescriptor *RequestSetLoad(const char *name, long mode)
{
    BankDescriptor *set;
    BankDescriptor *result;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 900);
    set = FindBankSet(name);
    if (!set) {
        SND_fn_vDisplayErrorEx(E_uwSndGenericWarning, "BankSet not found.", ERROR_LEVEL);
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 0;
    }
    result = set;
    switch (mode) {
    case REQUEST_START:
        StartSetLoad(set);
        break;
    case REQUEST_QUEUE:
        AddSetLoad(set);
        break;
    default:
        result = 0;
        break;
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
    return result;
}

// UpdateSetLoad: whether the load of a bank set is over
int UpdateSetLoad(BankDescriptor *set)
{
    BankFile *file = set->files;
    int has_failed = 0;
    int is_done = 1;
    long i;
    long j;

    for (i = 0; i < set->file_count && !has_failed && is_done; i++, file++) {
        if (file->loading) {
            switch (GetBankLoadStatus(file->loading)) {
            case BANK_LOAD_INVALID:
                set->state = 0;
                file->loading = 0;
                has_failed = 1;
                break;
            case BANK_LOAD_FAILED:
                set->state = BANK_SET_LOAD_FAILED;
                file->loading = 0;
                has_failed = 1;
                break;
            case BANK_LOAD_PENDING:
                is_done = 0;
                break;
            case BANK_LOAD_DONE:
                file->loading = 0;
                break;
            default:
                has_failed = 1;
                break;
            }
        }
    }
    if (has_failed) {
        file = set->files;
        set->state = BANK_SET_UNLOADING;
        for (j = 0; j < set->file_count; j++, file++) {
            SoundBank *bank = GetBank(file->name);

            if (bank && bank->set_count > 0) {
                if (bank->set_count == 1) {
                    file->unloading = RequestBankUnload(file->name);
                    if (!file->unloading) {
                        UNLOAD_SET_ERROR();
                    }
                }
                bank->set_count--;
            }
        }
    } else if (is_done) {
        set->state = BANK_SET_LOADED;
    }
    return is_done;
}

// UpdateActiveSets: does the next step of every bank set that is on its way
void UpdateActiveSets()
{
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 1089);
    UpdateBankRequests();
    BankSetList::Node *position = GActiveBankSets.GetFirst();
    while (position) {
        BankSetList::Node *node = position;
        BankDescriptor *set = GActiveBankSets.GetNext(position);
        int is_done = 0;

        switch (set->state) {
        case BANK_SET_LOADING:
            is_done = UpdateSetLoad(set);
            break;
        case BANK_SET_UNLOADING:
            is_done = UpdateSetUnload(set);
            break;
        }
        if (is_done) {
            GActiveBankSets.Remove(node);
        }
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
}

// RequestSetUnload: gives a bank set up by its name
static BankDescriptor *RequestSetUnload(const char *name, long mode)
{
    BankDescriptor *set;
    BankDescriptor *result;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBNK_C_FILE, 1127);
    set = FindBankSet(name);
    if (!set) {
        SND_fn_vDisplayErrorEx(E_uwSndGenericWarning, "BankSet not found.", ERROR_LEVEL);
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 0;
    }
    result = set;
    switch (mode) {
    case REQUEST_START:
        StartSetUnload(set);
        break;
    case REQUEST_QUEUE:
        AddSetUnload(set);
        break;
    default:
        result = 0;
        break;
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
    return result;
}

// LoadSetNow: loads a bank set and waits for it
static int LoadSetNow(const char *name)
{
    BankDescriptor *set = RequestSetLoad(name, REQUEST_START);
    BankLoadStatus status;

    if (set) {
        do {
            UpdateActiveSets();
            status = GetSetLoadStatus(set);
        } while (status == BANK_LOAD_PENDING);
        if (status == BANK_LOAD_DONE) {
            return 1;
        }
    }
    return 0;
}

// UnloadSetNow: unloads a bank set and waits for it
static int UnloadSetNow(const char *name)
{
    BankDescriptor *set = RequestSetUnload(name, REQUEST_START);
    BankUnloadStatus status;

    if (set) {
        do {
            UpdateActiveSets();
            status = GetSetUnloadStatus(set);
        } while (status == BANK_UNLOAD_PENDING);
        if (status == BANK_UNLOAD_DONE) {
            return 1;
        }
    }
    return 0;
}

// IsBankGone: whether a bank is unloaded or will be
static __forceinline int IsBankGone(SoundBank *bank)
{
    return !bank->is_loaded && (bank->state == BANK_UNLOADED || bank->state == BANK_UNLOADING ||
                                bank->state == BANK_UNLOAD_REQUESTED);
}

// ReloadSingleBanks: loads every bank again
void ReloadSingleBanks()
{
    BankList::Node *position = GBanks.GetFirst();

    while (GBankRequests.GetCount()) {
        UpdateBankRequests();
    }
    while (position) {
        SoundBank *bank = GBanks.GetNext(position);

        if (!IsBankGone(bank)) {
            UnloadBankNow(bank->name);
            LoadBankNow(bank->name, 0);
        }
    }
}

// StartBanks: prepares the loads of banks
int StartBanks()
{
    GBanks.Clear();
    GBankRequests.Clear();
    GBanksReady = 1;
    GBankLoader = new BankLoader;
    GBankUnloader = new BankUnloader;
    if (GBankLoader) {
        if (GBankUnloader) {
            return 1;
        }
        delete GBankLoader;
    }
    if (GBankUnloader) {
        delete GBankUnloader;
    }
    SND_fn_vDisplayErrorEx(E_uwSndMemoryAllocError, "Problem while Allocating memory.", ERROR_LEVEL);
    return 0;
}

// EndBanks: unloads every bank
int EndBanks()
{
    int result = 1;

    if (!GBanksReady) {
        SND_fn_vDisplayError(E_uwSndGenericWarning,
                             "ERROR: Cannot unload project, project has not been initialized yet.");
        return 0;
    }
    while (GBanks.GetCount()) {
        SoundBank *bank = GBanks.GetAt(GBanks.GetFirst());

        if (bank) {
            if (!IsBankGone(bank)) {
                int is_unloaded = UnloadBankNow(bank->name);

                result = result && is_unloaded;
            }
            if (bank->events) {
                SND_fn_vFreeSnd(bank->events);
                bank->events = 0;
            }
            if (bank->keeps_copy && bank->event_copy) {
                SND_fn_vFreeSnd(bank->event_copy);
            }
            SND_fn_vFreeSnd(bank);
        }
        GBanks.RemoveFirst();
    }
    FreeBankSets();
    GActiveBankSets.Clear();
    GBankRequests.Clear();
    GBankSetRequests.Clear();
    if (GBankLoader) {
        delete GBankLoader;
    }
    if (GBankUnloader) {
        delete GBankUnloader;
    }
    GBanksReady = 0;
    return result;
}

// LoadBank: loads a bank and waits for it
int __stdcall LoadBank(const char *name)
{
    if (!GBanksReady) {
        SND_fn_vDisplayError(E_uwSndGenericWarning,
                             "Cannot load Bank until InitDataLoad succeded.");
        return 0;
    }
    return LoadBankNow(name, 0);
}

// UnloadBank: unloads a bank and waits for it
int __stdcall UnloadBank(const char *name)
{
    return UnloadBankNow(name);
}

// LoadBankSet: loads a bank set and waits for it
int __stdcall LoadBankSet(const char *name)
{
    return LoadSetNow(name);
}

// UnloadBankSet: unloads a bank set and waits for it
int __stdcall UnloadBankSet(const char *name)
{
    return UnloadSetNow(name);
}

// StartBankLoad: asks for a bank
SoundBank *__stdcall StartBankLoad(const char *name)
{
    return RequestBankLoad(name, 0);
}

// StartBankUnload: gives a bank up
SoundBank *__stdcall StartBankUnload(const char *name)
{
    return RequestBankUnload(name);
}

// StartBankSetLoad: asks for a bank set
BankDescriptor *__stdcall StartBankSetLoad(const char *name, long mode)
{
    return RequestSetLoad(name, mode);
}

// StartBankSetUnload: gives a bank set up
BankDescriptor *__stdcall StartBankSetUnload(const char *name, long mode)
{
    return RequestSetUnload(name, mode);
}

// UpdateBanks: does the next step of the loads and unloads
void UpdateBanks()
{
    switch (GBankMode) {
    case BANKS_ALONE:
        UpdateBankRequests();
        break;
    case BANKS_IN_SETS:
        UpdateActiveSets();
        break;
    }
}

// StartSetRequests: carries out the requests for bank sets
void StartSetRequests()
{
    UpdateSetRequests();
}

// ReloadBankSets: loads every bank set again
void ReloadBankSets()
{
    BankSetList sets;

    UpdateSetRequests();
    while (GActiveBankSets.GetCount()) {
        UpdateActiveSets();
    }
    BankDescriptor *set = GBankSets.items;
    for (long i = 0; i < GBankSets.count; i++, set++) {
        switch (set->state) {
        case BANK_SET_LOADED:
            UnloadSetNow(set->name);
            sets.AddLast(set);
            break;
        }
    }
    while (sets.GetCount()) {
        LoadSetNow(sets.RemoveFirst()->name);
    }
}

// ReloadBanks: loads the banks of the new language
void ReloadBanks()
{
    if (GBanksReady) {
        switch (GBankMode) {
        case BANKS_ALONE:
            ReloadSingleBanks();
            break;
        case BANKS_IN_SETS:
            ReloadBankSets();
            break;
        }
    }
}

// The members of the lists of this file. A request has no comparison, which Find needs.
template class SoundList<SoundBank *, SoundBank *const &>;
template class SoundList<BankDescriptor *, BankDescriptor *const &>;
template SoundList<BankRequest, const BankRequest &>::SoundList();
template int SoundList<BankRequest, const BankRequest &>::IsEmpty();
template SoundList<BankRequest, const BankRequest &>::Node *SoundList<BankRequest, const BankRequest &>::GetFirst();
template BankRequest &SoundList<BankRequest, const BankRequest &>::GetFirstValue();
template BankRequest &SoundList<BankRequest, const BankRequest &>::GetNext(Node *&position);
template BankRequest SoundList<BankRequest, const BankRequest &>::RemoveFirst();
template void SoundList<BankRequest, const BankRequest &>::AddLast(const BankRequest &value);
template void SoundList<BankRequest, const BankRequest &>::Clear();
template void SoundList<BankRequest, const BankRequest &>::Remove(Node *node);
template SoundList<BankSetRequest, const BankSetRequest &>::SoundList();
template int SoundList<BankSetRequest, const BankSetRequest &>::IsEmpty();
template SoundList<BankSetRequest, const BankSetRequest &>::Node *SoundList<BankSetRequest, const BankSetRequest &>::GetFirst();
template BankSetRequest &SoundList<BankSetRequest, const BankSetRequest &>::GetFirstValue();
template BankSetRequest &SoundList<BankSetRequest, const BankSetRequest &>::GetNext(Node *&position);
template BankSetRequest SoundList<BankSetRequest, const BankSetRequest &>::RemoveFirst();
template void SoundList<BankSetRequest, const BankSetRequest &>::AddLast(const BankSetRequest &value);
template void SoundList<BankSetRequest, const BankSetRequest &>::Clear();
template void SoundList<BankSetRequest, const BankSetRequest &>::Remove(Node *node);
