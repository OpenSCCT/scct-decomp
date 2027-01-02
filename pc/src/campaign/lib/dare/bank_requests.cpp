// bank_requests.cpp -- asks for a sound bank, gives one up and takes requests back (sndldbnk.c)
#include "sound_banks.h"
#include "resource_load.h"
#include "sound_bank_loader.h"
#include "sound_project.h"
#include <stdio.h>

#define ERROR_LEVEL 3

enum BankOperation { OPERATION_LOAD = 0, OPERATION_UNLOAD = 1 };

enum BankRequestMode { REQUEST_START = 0, REQUEST_QUEUE = 1 };

enum BankMode { BANKS_ALONE = 1, BANKS_IN_SETS = 2 };

enum BankUnloadStatus { BANK_UNLOAD_INVALID, BANK_UNLOAD_PENDING, BANK_UNLOAD_DONE };

// VIEW: globals of sndldbnk.c, which are static there, to be joined with sound_banks.h
#define GBankRequests s_BankRequests
static BankRequestList GBankRequests;

// VIEW: functions of sndldbnk.c that stand in other files, to be joined with sound_banks.h
BankUnloadStatus GetBankUnloadStatus(SoundBank *bank);
SoundBank *FindBank(const char *name, int create);
void AddBankRequest(long operation, SoundBank *bank);
void UpdateBankRequests();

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
        AddBankRequest(OPERATION_LOAD, bank);
        bank->state = BANK_RELOAD_REQUESTED;
        break;
    case BANK_LOAD_ABORTED:
    case BANK_UNLOADED:
        AddBankRequest(OPERATION_LOAD, bank);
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
