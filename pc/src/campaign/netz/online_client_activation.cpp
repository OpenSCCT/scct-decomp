// online_client_activation.cpp -- the answer to the question whether the CD key is genuine
//
// The names of the section and of its entries are those of the player's file. All others are
// invented.
#include "online_client_keys.h"
#include "byte_copy.h"
#include "../core/config_cache.h"

extern FConfigCache *GConfig;

#define KEY_SECTION L"CDKEY"
#define SCRAMBLE_KEY (const BYTE *)"SomeMacAddress"
enum { SCRAMBLE_KEY_SIZE = 4 };             // no more of it is used

// COnlineClient::ReceiveActivation: keeps the three parts of the key in the player's file. Without
// an answer the question is repeated once.
void COnlineClient::ReceiveActivation(const CdKeyResult &Result, const UbiAddress *From,
                                      const BYTE *ActivationId, const BYTE *InGlobalId)
{
    if (Result.bSuccess) {
        PendingAction = PENDING_None;
        FString FileName;
        GetAccountsFileName(&FileName);
        CopyBytes(Activation.Id, ActivationId, sizeof(Activation.Id));
        CopyBytes(GlobalId.Id, InGlobalId, sizeof(GlobalId.Id));

        BYTE Key[0x18];
        CopyBytes(Key, CdKey.Key, sizeof(Key));
        Scramble(Key, sizeof(Key), SCRAMBLE_KEY, SCRAMBLE_KEY_SIZE);
        FString KeyText = MakeHexString(Key, sizeof(Key));
        const TCHAR *Value = *KeyText;
        GConfig->SetString(KEY_SECTION, L"KEYID", Value, *FileName);

        BYTE Id[0x10];
        CopyBytes(Id, ActivationId, sizeof(Id));
        Scramble(Id, sizeof(Id), SCRAMBLE_KEY, SCRAMBLE_KEY_SIZE);
        FString IdText = MakeHexString(Id, sizeof(Id));
        GConfig->SetString(KEY_SECTION, L"ACTID", *IdText, *FileName);

        BYTE Global[0x10];
        CopyBytes(Global, GlobalId.Id, sizeof(Global));
        Scramble(Global, sizeof(Global), SCRAMBLE_KEY, SCRAMBLE_KEY_SIZE);
        FString GlobalText = MakeHexString(Global, sizeof(Global));
        GConfig->SetString(KEY_SECTION, L"GLOID", *GlobalText, *FileName);

        if (CdKeyProc) {
            CdKeyProc(CdKeyContext, CDKEY_MSG_Activated);
        }
        GConfig->Flush(1, *FileName);
        bHasActivation = true;
        bNewActivation = true;
    } else {
        switch (Result.Error) {
        case 1:
            if (CdKeyTimeout == CDKEY_FIRST_TIMEOUT) {
                CdKeyTimeout = CDKEY_SECOND_TIMEOUT;
                RequestState = REQUEST_Activation;
                if (CdKeyProc) {
                    CdKeyProc(CdKeyContext, CDKEY_MSG_Waiting);
                }
            } else {
                PendingAction = PENDING_None;
                SetError(ERRORFROM_CdKey, Result.Error, 1);
                if (CdKeyProc) {
                    CdKeyProc(CdKeyContext, CDKEY_MSG_NoAnswer);
                }
            }
            break;
        case 2:
            SetError(ERRORFROM_CdKey, Result.Error, 1);
            PendingAction = PENDING_None;
            if (CdKeyProc) {
                CdKeyProc(CdKeyContext, CDKEY_MSG_Failed);
            }
            break;
        case 4:
            SetError(ERRORFROM_CdKey, Result.Error, 1);
            PendingAction = PENDING_None;
            if (CdKeyProc) {
                CdKeyProc(CdKeyContext, CDKEY_MSG_Invalid);
            }
            break;
        case 3:
        case 5:
            SetError(ERRORFROM_CdKey, Result.Error, 1);
            PendingAction = PENDING_None;
            if (CdKeyProc) {
                CdKeyProc(CdKeyContext, CDKEY_MSG_Refused);
            }
            break;
        }
    }
}
