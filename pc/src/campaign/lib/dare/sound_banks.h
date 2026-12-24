// sound_banks.h -- the sound banks of a project that does not use maps
#ifndef CAMPAIGN_LIB_DARE_SOUND_BANKS_H
#define CAMPAIGN_LIB_DARE_SOUND_BANKS_H

#include "sound_maps.h"

// All names are invented.

/* __FILE__ of the original translation unit. */
#define SNDLDBNK_C_FILE \
    "\\build\\splintercellx-pc\\patch\\SplinterCell2\\technology-group\\sound\\dare\\private" \
    "\\engine\\common\\src\\sndldbnk.c"

struct SoundBank;

// A bank that a bank set needs.
struct BankFile {
    char name[0x24];
    SoundBank *loading;
    SoundBank *unloading;
};

enum BankSetState {
    BANK_SET_LOADING = 1,
    BANK_SET_LOADED = 2,
    BANK_SET_LOAD_FAILED = 3,
    BANK_SET_UNLOADING = 4,
    BANK_SET_UNLOADED = 5
};

// A bank set as the project file lists it.
struct BankDescriptor {
    char name[0x24];
    long state;
    BankFile *files;
    long file_count;
};

struct BankDescriptorList {
    BankDescriptor *items;
    long count;
};

int StartBanks();
int EndBanks();
void ReloadBanks();
void SetBankDescriptors(const BankDescriptorList *list);
void FreeBankDescriptors();
long GetBankEventCount();
int __stdcall GetBankEventIds(unsigned long *ids, unsigned long size);

#endif
