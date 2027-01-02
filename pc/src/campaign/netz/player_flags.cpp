// player_flags.cpp -- what this station tells the other one about its player
#include <string.h>

#include "session_object_views.h"

INT SendOwnInformation();                             // 0x5b950: invented name

// PlayerInformation::SetNumbers (0x5b610): stores two numbers of a player. The name is invented.
void Quazal::PlayerInformation::SetNumbers(INT First, INT Second)
{
    unk_c0 = First;
    unk_c4 = Second;
}

// CopyAddressText (0x5b770): writes an internet address as text. The name is invented, the import
// names inet_ntoa.
char *CopyAddressText(unsigned long Address, char *Text, INT Size)
{
    return strncpy(Text, inet_ntoa(Address), Size);
}

// SetPlayerWaiting (0x5baf0): tells the other station that this player waits. The name is invented.
void SetPlayerWaiting(UBOOL bWaiting)
{
    GetLocalInformation()->bWaiting = bWaiting != 0;
    GetLocalInformation()->Update();
}

// SetPlayerReady (0x5bb10): tells the other station that this player can go on. The name is
// invented.
void SetPlayerReady(UBOOL bReady)
{
    GetLocalInformation()->bReady = bReady != 0;
    GetLocalInformation()->Update();
}

// SetLocalNumber (0x5bb30): stores a number of this player and tells the other station. The name is
// invented.
void SetLocalNumber(INT Value)
{
    if (IsInAnyState()) {
        GetLocalInformation()->Unk_10aa0c30(Value);
        GetLocalInformation()->Update();
    }
}

// SetLocalNumber2 (0x5bb80): stores another number of this player and tells the other station. The
// name is invented.
void SetLocalNumber2(INT Value)
{
    if (IsInAnyState()) {
        GetLocalInformation()->Unk_10aa0c90(Value);
        GetLocalInformation()->Update();
    }
}

// SetPlayerFlagD4 (0x5d9c0): stores a flag of this player. The name is invented.
UBOOL SetPlayerFlagD4(BYTE bValue, UBOOL bSend)
{
    if (GUnk_111f55a8)
        GetLocalInformation()->unk_d4 = bValue;
    if (bSend)
        return SendLocalInformation();
    return 1;
}

// SetPlayerFlag8A (0x5dbb0): stores a flag of this player. The name is invented.
UBOOL SetPlayerFlag8A(BYTE bValue, UBOOL bSend)
{
    if (GUnk_111f55a8)
        GetLocalInformation()->unk_8a = bValue;
    if (bSend)
        return SendLocalInformation();
    return 1;
}

// SetHostFlag8E (0x5dc70): stores a flag of the player that hosts the match. The name is invented.
UBOOL SetHostFlag8E(BYTE bValue, UBOOL bSend)
{
    UBOOL bIsHost = GUnk_111f55a8 && IsInFirstState();
    if (!bIsHost)
        return 0;
    if (GUnk_111f55a8)
        GetLocalInformation()->unk_8e = bValue;
    if (bSend)
        return SendOwnInformation();
    return 1;
}

// SetLocalNumbers (0x5dd30): stores two numbers of this player. The name is invented.
UBOOL SetLocalNumbers(INT First, INT Second, UBOOL bSend)
{
    if (GUnk_111f55a8)
        GetLocalInformation()->SetNumbers(First, Second);
    if (bSend)
        return SendLocalInformation();
    return 1;
}

// GetPlayer (0x5de00): copies what is known of a player. The name is invented.
void GetPlayer(Quazal::PlayerInformation *Information, FSessionPlayer *Player)
{
    if (Information) {
        appStrncpy(Player->Name, Information->Name.GetText(), 20);
        Player->bHasVoice = Information->bHasVoice;
        Player->unk_28 = Information->bReady;
        Player->unk_2a = Information->unk_8c;
        Player->Number = Information->Number;
        Player->unk_2c = Information->unk_b8;
        Player->unk_31 = Information->unk_8e;
        Player->unk_32 = Information->unk_88;
        Player->unk_33 = Information->unk_b4;
        Player->unk_7c = Information->unk_c0;
        Player->unk_80 = Information->unk_c4;
        Player->unk_84 = Information->unk_bc;
        Player->unk_34 = Information->unk_d4;
        for (INT i = 0; i < 0x11; i++)
            Player->Statistics[i] = Information->Statistics[i];
    }
}
