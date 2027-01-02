// online_client_key_checks.cpp -- the host has the CD keys of other players checked
//
// All names are invented.
#include "online_client_keys.h"

// What the CD key server says of a player.
enum { CDKEY_STATUS_Valid = 2 };            // guess

// COnlineClient::ReceiveValidation: the CD key server answers for another player. Without an
// answer the question is repeated once. A player who fails the check is sent away.
void COnlineClient::ReceiveValidation(const CdKeyResult &Result, const UbiAddress *From,
                                      const BYTE *Id, DWORD Status, const BYTE *InGlobalId)
{
    if (Result.bSuccess) {
        switch (Status) {
        case CDKEY_STATUS_Valid:
            AnswerCheck(Result.Request, 1, 1);
            break;
        default:
            AnswerCheck(Result.Request, 1, 0);
            Unk_10962e20(Id);
            break;
        }
    } else {
        switch (Result.Error) {
        case 1:
            if (CdKeyTimeout == CDKEY_FIRST_TIMEOUT) {
                CdKeyTimeout = CDKEY_SECOND_TIMEOUT;
                char Game[0x21];
                strncpy(Game, GOnlineCdKeyGame, 0x20);
                UbiCdKeyValidate(CdKeyProcess, From, Id, Game, CdKeyTimeout);
            } else {
                AnswerCheck(Result.Request, 1, 0);
                Unk_10962e20(Id);
            }
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            AnswerCheck(Result.Request, 1, 0);
            SetError(ERRORFROM_CdKey, Result.Error, 1);
            Unk_10962e20(Id);
            break;
        }
    }
}

// COnlineClient::CheckPlayer: asks the CD key server about a player who entered the room.
bool COnlineClient::CheckPlayer(const FOnlineAuthorization *Id)
{
    if (!CdKeyProcess) {
        return false;
    }
    if (IsPlayerChecked(Id)) {
        return false;
    }

    CdKeyTimeout = CDKEY_FIRST_TIMEOUT;
    char Game[0x21];
    strncpy(Game, GOnlineCdKeyGame, 0x20);
    FOnlineCheckedPlayer Player;
    Player.Authorization = *Id;
    Player.bAccepted = 0;
    Player.bAnswered = 0;
    Player.Request = UbiCdKeyValidate(CdKeyProcess, &CdKeyServer, Id->Id, Game, CdKeyTimeout);
    EnterCriticalSection(&GOnlineLock);
    CheckedPlayers.push_back(Player);
    LeaveCriticalSection(&GOnlineLock);
    return true;
}
