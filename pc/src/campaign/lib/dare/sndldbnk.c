/* sndldbnk.c -- functions at file offsets 0x74d730 to 0x74dc60. */

#include "bank_layout.h"

/* Resources and events of the bank in use by index (sndldbnk.c) */

/* SND_fn_pGetBinRes_Bank */
tdstBlockResourceMem *__stdcall SND_fn_pGetBinRes_Bank(unsigned long _ulBinId)
{
    tdstBankElement *bank;
    if (bank_manager) {
        bank = sound_current_bank(bank_manager);
        if (bank && bank->pResMemList)
            return bank->pResMemList + _ulBinId;
    }
    return 0;
}

/* SND_fn_pGetBinEvent_Bank */
SND_tdstBlockEvent *__cdecl SND_fn_pGetBinEvent_Bank(unsigned long _ulBinId)
{
    tdstBankElement *bank;
    if (bank_manager) {
        bank = sound_current_bank(bank_manager);
        if (bank && bank->pEventList)
            return bank->pEventList + _ulBinId;
    }
    return 0;
}

/* A resource of the loaded banks by editor identifier (sndldbnk.c) */

/* SND_fn_pstGetResFromEdIdSnd_Bank */
tdstBlockResourceMem *__stdcall SND_fn_pstGetResFromEdIdSnd_Bank(unsigned long ulEdId)
{
    BankListNode *node = bank_list_first;
    while (node) {
        BankListNode *current = node;
        tdstBankElement *bank;
        node = node->next;
        bank = current->item;
        if (bank->bLoaded) {
            long i;
            for (i = 0; i < bank->pBankHeader->resource_count; ++i) {
                if (bank->pResMemList[i].Id == ulEdId)
                    return &bank->pResMemList[i];
            }
        }
    }
    return 0;
}
