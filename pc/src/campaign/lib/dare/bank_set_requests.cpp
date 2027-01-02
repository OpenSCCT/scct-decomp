// bank_set_requests.cpp -- works through the requests for bank sets (sndldbnk.c)
#include "sound_banks.h"
#include "resource_load.h"
#include "sound_bank_loader.h"
#include "sound_project.h"
#include <stdio.h>

#define ERROR_LEVEL 3

enum BankOperation { OPERATION_LOAD = 0, OPERATION_UNLOAD = 1 };

enum BankRequestMode { REQUEST_START = 0, REQUEST_QUEUE = 1 };

enum BankMode { BANKS_ALONE = 1, BANKS_IN_SETS = 2 };

#define LOAD_SET_ERROR() \
    SND_fn_vDisplayError(E_uwSndGenericWarning, "Error while loading a bank of a BankSet.")

#define UNLOAD_SET_ERROR() \
    SND_fn_vDisplayError(E_uwSndGenericWarning, "Error while unloading a bank of a BankSet.")

// VIEW: globals of sndldbnk.c, which are static there, to be joined with sound_banks.h
#define GBankSetRequests s_SetRequests
#pragma bss_seg(".bss$00")
static BankSetRequestList GBankSetRequests;
#define GBanks s_Banks
#pragma bss_seg(".bss$01")
static BankList GBanks;
#pragma bss_seg()

// VIEW: functions of sndldbnk.c that stand in other files, to be joined with sound_banks.h
SoundBank *FindBank(const char *name, int create);
void AddBankRequest(long operation, SoundBank *bank);
SoundBank *RequestBankLoad(const char *name, int keeps_copy);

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
    case BANK_LOAD_ABORTED:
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
            AddBankRequest(OPERATION_UNLOAD, bank);
            bank->state = BANK_UNLOAD_REQUESTED;
        }
        break;
    case BANK_LOADED:
        AddBankRequest(OPERATION_UNLOAD, bank);
        bank->state = BANK_UNLOAD_REQUESTED;
        break;
    default:
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 0;
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
    return bank;
}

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
