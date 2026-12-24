// hacking_gameplay_methods.cpp -- AEHackingGameplay, the device with which the player finds an
// address
#include "../../core/app_text.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../interactions/interact_object.h"
#include "../mission/echelon_level_info.h"
#include "../pawn/echelon_pawn.h"
#include "../player/coop_player_controller.h"
#include "../player/echelon_player_controller.h"
#include "hacking_gameplay.h"

// How one part of an address stands to another. The names are invented.
enum EPartOrder {
    PO_Less,
    PO_Equal,
    PO_Greater,
};

// ComparePart: compares one part of two addresses. The name is invented.
inline EPartOrder ComparePart(const INT &A, const INT &B)
{
    if (A > B)
        return PO_Greater;
    if (A != B)
        return PO_Less;
    return PO_Equal;
}

// CompareAddresses: compares two addresses part by part. The name is invented.
EPartOrder CompareAddresses(const FstHackingPassBit &A, const FstHackingPassBit &B)
{
    for (INT i = 0; i < A.PassBits.Num(); i++) {
        EPartOrder Order = ComparePart(A.PassBits(i), B.PassBits(i));
        if (Order != PO_Equal)
            return Order;
    }
    return PO_Equal;
}

// AEHackingGameplay::UpdateProgressBar: shows the time that is left.
void AEHackingGameplay::UpdateProgressBar()
{
    if (IconProgressTime) {
        IconProgressTime->SetDrawScale3D(FVector(1.0f, GetProgress(), 1.0f));
        IconProgressTime->ObjectState = !IsAbortable();
    }
}

// AEHackingGameplay::SetHackingResult: ends the search.
void AEHackingGameplay::SetHackingResult(const eHackingResult &res, UBOOL bCallPost)
{
    bActive = 0;
    UBOOL bSuccess = 0;
    switch (res) {
    case HCKRES_ChosenPassBit:
        if (iSelectedPassBit == iChosenPassBit) {
            HackedObject->Hacked(GOEV_HackSuccess, Hacker);
            Hacker->EPawn->PlayActorSound(HackSuccess, 3, 0, 0, 0, 0);
            bSuccess = 1;
        } else {
            HackedObject->Hacked(GOEV_HackFailed, Hacker);
            eventPlayHackFailure();
        }
        break;
    case HCKRES_Aborted:
        if (!IsAbortable())
            HackedObject->Hacked(GOEV_HackFailed, Hacker);
        break;
    case HCKRES_FailTimeOut:
        HackedObject->Hacked(GOEV_HackFailed, Hacker);
        break;
    }
    if (!bSuccess)
        ((AEchelonLevelInfo *)Level)->IncrementHackingLevel(HackedObject);
    Hacker->EPawn->PlayActorSound(StopHackLoop, 3, 0, 0, 0, 0);

    static FName s_CoopHackRopePrimary(L"s_CoopHackRopePrimary", FNAME_Intrinsic);
    AEInteractObject *Used = Hacker->GetStateName() == s_CoopHackRopePrimary ?
        ((AECoopPlayerController *)Hacker)->SecondInteraction : Hacker->Interaction;
    if (Used && bCallPost)
        Used->PostInteract(Hacker);
}

// AEHackingGameplay::UpdatePart: shows one part of the device and makes it when it is missing.
void AEHackingGameplay::UpdatePart(AEGameplayObject **part, AActor *partBase, const BYTE &val,
    const FVector &pos, const FRotator &rot)
{
    if (!*part)
        *part = Cast<AEGameplayObject>(XLevel->SpawnActor(
            AEGameplayObject::StaticClass(), NAME_None, Location, Rotation, 0, 0, 0, this));
    (*part)->SetCollision(0);
    (*part)->SetStaticMesh(HighResMeshes(val));
    (*part)->SetBase(partBase);
    (*part)->SetRelativeLocation(pos);
    (*part)->SetRelativeRotation(rot);
    (*part)->bElectricObject = bElectricObject;
    (*part)->HeatIntensity = HeatIntensity;
    (*part)->bRenderAtEndOfFrame = bRenderAtEndOfFrame;
    (*part)->bRemote = Hacker->bRemote;
}

// AEHackingGameplay::UpdateScannedIP: shows the addresses that were found.
void AEHackingGameplay::UpdateScannedIP(const UBOOL &bInit)
{
    for (INT i = 0; i < HackingPassBits.Num(); i++) {
        FstHackingPassBit &Address = HackingPassBits(i);
        if (!Address.ip.IpNumbers.Num())
            Address.ip.IpNumbers.AddZeroed(4);
        FVector Pos = i < 8 ? PalmTopStartPos : PalmBottomStartPos;
        Pos.Z -= (i % 8) * RowHeight;
        for (INT j = 0; j < Address.ip.IpNumbers.Num(); j++) {
            FRotator Rot(0, 0, 0);
            UpdatePart(&Address.ip.IpNumbers(j), this, GetEnumPart(Address.PassBits(j), j), Pos,
                Rot);
            INT Gap = j == 0 ? 12 : 8;
            Pos.Y -= Gap + 4;
            if (bInit || Address.ip.IpNumbers(j)->ObjectState)
                Address.ip.IpNumbers(j)->ObjectState = !Address.bEliminated;
        }
        Pos.Y += 4.0f;
        if (i == iSelectedPassBit)
            HackPalmSel->SetRelativeLocation(Pos);
    }
}

// AEHackingGameplay::UpdateBitsetBox: shows the address on the device and the part that is
// selected.
void AEHackingGameplay::UpdateBitsetBox(const UBOOL &bInit)
{
    if (!BitSet.ip.IpNumbers.Num())
        BitSet.ip.IpNumbers.AddZeroed(4);
    if (!HackDeviceSels.Num())
        HackDeviceSels.AddZeroed(4);
    FVector Pos = DeviceStartPos;
    for (INT i = 0; i < BitSet.ip.IpNumbers.Num(); i++) {
        FRotator Rot(0, 0, 0);
        UpdatePart(&BitSet.ip.IpNumbers(i), HackDevice, GetEnumPart(BitSet.PassBits(i), i), Pos,
            Rot);
        Pos.Y -= i == 0 ? 15 : 11;
        UBOOL bSame = BitSet.PassBits(i) == HackingPassBits(iChosenPassBit).PassBits(i);
        if (bInit || BitSet.ip.IpNumbers(i)->ObjectState != 2)
            BitSet.ip.IpNumbers(i)->ObjectState = bSame ? 1 : 0;
    }
    Pos = DeviceStartPos + FVector(0, 1.0f, 1.0f);
    for (INT j = 0; j < HackDeviceSels.Num(); j++) {
        UpdatePart(&HackDeviceSels(j), HackDevice, j == 0 ? eHACK_NbSel_3 : eHACK_NbSel_2, Pos);
        Pos.Y -= j == 0 ? 15 : 11;
        HackDeviceSels(j)->ObjectState = j == iSelectedBit;
    }
}

// AEHackingGameplay::UpdateBitsetIP: changes the parts that are not locked by chance.
void AEHackingGameplay::UpdateBitsetIP(const UBOOL &bInit)
{
    if (!BitSet.PassBits.Num())
        BitSet.PassBits.AddZeroed(4);
    for (INT i = 0; i < 4; i++) {
        if (LockedBits(i))
            continue;
        FLOAT Chance = appFrand();
        if (bInit) {
            INT NumParts = ColumnNumbers(i).EnumBit.Num();
            BitSet.PassBits(i) = (INT)(Chance * NumParts) % NumParts;
        } else if (Chance <= 0.5f) {
            INT Old = BitSet.PassBits(i);
            INT New;
            do {
                FLOAT Again = appFrand();
                New = (INT)(Again * ColumnNumbers(i).EnumBit.Num()) % ColumnNumbers(
                    i).EnumBit.Num();
            } while (New == Old);
            BitSet.PassBits(i) = New;
        }
    }
    UpdateBitsetBox(bInit);
}

// AEHackingGameplay::GetNewSelection: selects the next address up or down that is still possible.
INT AEHackingGameplay::GetNewSelection(const UBOOL &bUp, const UBOOL &bAuto)
{
    INT New = iSelectedPassBit;
    INT Old = New;
    UBOOL bUpward = bUp;
    INT Step = bUpward ? -1 : 1;
    do {
        New += Step;
        if (New < 0) {
            return bAuto ? GetNewSelection(!bUpward, 0) : Old;
        } else if (New > HackingPassBits.Num() - 1) {
            return !bAuto ? Old : GetNewSelection(!bUpward, 0);
        }
    } while (HackingPassBits(New).bEliminated);
    iSelectedPassBit = New;
    UpdateScannedIP();
    return iSelectedPassBit;
}

// AEHackingGameplay::GetNewBit: selects the part to the left or to the right.
INT AEHackingGameplay::GetNewBit(const UBOOL &bLeft)
{
    INT New = iSelectedBit;
    if (bLeft) {
        if (New > 0)
            New--;
    } else if (New < 3) {
        New++;
    }
    iSelectedBit = New;
    UpdateBitsetBox(0);
    return iSelectedBit;
}

// AEHackingGameplay::LockBit: keeps the selected part when it is the right one. Addresses with
// another part drop out.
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
    UBOOL bOpen = 0;
    for (INT m = 0; m < LockedBits.Num(); m++) {
        if (!LockedBits(m)) {
            bOpen = 1;
            break;
        }
    }
    if (!bOpen && CompareAddresses(BitSet, HackingPassBits(iChosenPassBit)) == PO_Equal) {
        iSelectedPassBit = iChosenPassBit;
        SetHackingResult(HCKRES_ChosenPassBit);
    }
}

// AEHackingGameplay::Tick: overrides the virtual function in slot 44.
UBOOL AEHackingGameplay::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;
    if (!bActive)
        return 0;
    fUpdateElapsedTime += DeltaTime;
    if (fUpdateElapsedTime > CurrentHackInfo.fUpdateStep) {
        fUpdateElapsedTime -= CurrentHackInfo.fUpdateStep;
        fCurrentDuration += 1.0f;
        if (fCurrentDuration >= CurrentHackInfo.fDuration) {
            SetHackingResult(HCKRES_FailTimeOut);
            return 1;
        }
        UpdateBitsetIP();
    }
    UpdateProgressBar();
    return 1;
}
