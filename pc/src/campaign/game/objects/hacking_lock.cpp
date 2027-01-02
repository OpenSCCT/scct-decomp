// hacking_lock.cpp -- AEHackingGameplay: the texts of the display and the lock on one part of the address
// The names come from the class in the scripts and from the Versus sources.

#include "../../core/app_text.h"
#include "../../level/level.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "hacking_gameplay.h"

// How two parts or two addresses stand to each other. The names are invented.
enum EPartOrder {
    PO_Less,
    PO_Equal,
    PO_Greater
};

EPartOrder CompareAddresses(const FstHackingPassBit &A, const FstHackingPassBit &B);  // 0x2f39b0

// How one part of an address stands to another one. The name is invented.
static inline EPartOrder ComparePart(const INT &A, const INT &B)
{
    if (A > B)
        return PO_Greater;
    if (A != B)
        return PO_Less;
    return PO_Equal;
}

// AEHackingGameplay::GetEnumString (0x2f3cb0) -- the text of one part in one column of the display.
TCHAR *AEHackingGameplay::GetEnumString(const INT &bit, INT c) const
{
    return (TCHAR *)*ColumnNumbers(c).TextBit(bit);
}

// Whether the player holds every part. The name is invented.
static inline UBOOL IsAllLocked(AEHackingGameplay *Game)
{
    for (INT i = 0; i < Game->LockedBits.Num(); i++) {
        if (!Game->LockedBits(i))
            return 0;
    }
    return 1;
}

// AEHackingGameplay::LockBit (0x2f4de0) -- keeps the chosen part when it is the right one. Addresses with another part
// drop out, the last one left ends the game.
void AEHackingGameplay::LockBit()
{
    if (LockedBits(iSelectedBit) || !CurrentHackInfo.iNbLocks)
        return;
    CurrentHackInfo.iNbLocks--;
    if (BitSet.PassBits(iSelectedBit) == HackingPassBits(iChosenPassBit).PassBits(iSelectedBit))
        LockedBits(iSelectedBit) = !LockedBits(iSelectedBit);
    UpdatePart(&IconLockQty, HackDevice, (BYTE)(eHACK_Lock_0 + CurrentHackInfo.iNbLocks),
        LockLeftPos);
    for (INT i = 0; i < LockedBits.Num(); i++) {
        if (LockedBits(i))
            BitSet.ip.IpNumbers(i)->ObjectState = 2;
    }
    Hacker->EPawn->PlayActorSound(HackLock, 3, 0, 0, 0, 0);

    UBOOL bChanged = 0;
    for (INT j = 0; j < LockedBits.Num(); j++) {
        if (!LockedBits(j))
            continue;
        for (INT k = 0; k < HackingPassBits.Num(); k++) {
            FstHackingPassBit &Address = HackingPassBits(k);
            if (!Address.bEliminated && ComparePart(Address.PassBits(j),
                    BitSet.PassBits(j)) != PO_Equal) {
                Address.bEliminated = 1;
                bChanged = 1;
            }
        }
    }
    if (bChanged) {
        if (HackingPassBits(iSelectedPassBit).bEliminated)
            iSelectedPassBit = GetNewSelection(1, 1);
        UpdateScannedIP();
    }
    if (IsAllLocked(this)) {
        INT Chosen = iChosenPassBit;
        if (CompareAddresses(BitSet, HackingPassBits(Chosen)) == PO_Equal) {
            iSelectedPassBit = Chosen;
            SetHackingResult(HCKRES_ChosenPassBit);
        }
    }

}
