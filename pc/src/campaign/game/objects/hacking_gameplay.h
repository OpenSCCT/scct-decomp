// hacking_gameplay.h -- AEHackingGameplay
#ifndef CAMPAIGN_GAME_OBJECTS_HACKING_GAMEPLAY_H
#define CAMPAIGN_GAME_OBJECTS_HACKING_GAMEPLAY_H

#include "gameplay_object.h"
#include "../event_names.h"

class AEGameplayObject;
class AActor;
class AEPlayerController;
class USound;
class UStaticMesh;
struct FstHackedDevice;

enum eHackPart {
    eHACK_Device,
    eHACK_Plug,
    eHACK_AntennaLight,
    eHACK_ProgressBar,
    eHACK_Locked,
    eHACK_UnLocked,
    eHACK_Lock_0,
    eHACK_Lock_1,
    eHACK_Lock_2,
    eHACK_Lock_3,
    eHACK_Lock_4,
    eHACK_Lock_5,
    eHACK_Lock_6,
    eHACK_Lock_7,
    eHACK_Lock_8,
    eHACK_Dot,
    eHACK_10,
    eHACK_20,
    eHACK_30,
    eHACK_40,
    eHACK_66,
    eHACK_67,
    eHACK_68,
    eHACK_69,
    eHACK_191,
    eHACK_192,
    eHACK_193,
    eHACK_194,
    eHACK_NbSel_3,
    eHACK_NbSel_2,
    eHACK_Sel,
};

enum eHackingResult {
    HCKRES_ChosenPassBit,
    HCKRES_Aborted,
    HCKRES_FailTimeOut,
};

// Echelon.EHackingGameplay.stVisualIP: 0xc bytes
struct FstVisualIP {
    TArray<AEGameplayObject *> IpNumbers;
};

// Echelon.EHackingGameplay.stHackingPassBit: 0x1c bytes
struct FstHackingPassBit {
    TArray<INT> PassBits;
    FstVisualIP ip;
    DWORD bEliminated : 1;
};

// Echelon.EHackingGameplay.stHackingInfo: 0x10 bytes
struct FstHackingInfo {
    FLOAT fUpdateStep;
    FLOAT fDuration;
    INT iNbLocks;
    FLOAT fAbortRange;
};

// Echelon.EHackingGameplay.stHackingTextBit: 0x18 bytes
struct FstHackingTextBit {
    TArray<BYTE> EnumBit;  // eHackPart
    TArray<FString> TextBit;
};

// Echelon.EHackingGameplay: 0x510 bytes, 180 virtual functions
class AEHackingGameplay : public AEGameplayObject {
public:
    AEPlayerController *Hacker;
    AEGameplayObject *HackedObject;
    AEGameplayObject *HackDevice;
    AEGameplayObject *Plug;
    AEGameplayObject *AntennaLight;
    AEGameplayObject *HackPalmSel;
    AEGameplayObject *IconProgressTime;
    AEGameplayObject *IconLockStatus;
    AEGameplayObject *IconLockQty;
    TArrayNoInit<AEGameplayObject *> HackDeviceSels;
    TArrayNoInit<UStaticMesh *> HighResMeshes;
    FVector PalmTopStartPos;
    FVector PalmBottomStartPos;
    FVector DeviceProgressPos;
    FVector DeviceStartPos;
    FVector DeviceStatusPos;
    FVector LockLeftPos;
    FLOAT CodeWidth;
    FLOAT DotWidth;
    FLOAT RowHeight;
    TArrayNoInit<FstHackingInfo> HackingInfos;
    TArrayNoInit<FstHackingPassBit> HackingPassBits;
    TArrayNoInit<FstHackingTextBit> ColumnNumbers;
    FstHackingInfo CurrentHackInfo;
    INT iChosenPassBit;
    INT iSelectedPassBit;
    INT iSelectedBit;
    FLOAT fCurrentDuration;
    FLOAT fUpdateElapsedTime;
    FstHackingPassBit BitSet;
    TArrayNoInit<DWORD> LockedBits;
    DWORD bActive : 1;
    USound *HackLoop;
    USound *StopHackLoop;
    USound *HackLock;
    USound *HackSuccess;

    virtual ~AEHackingGameplay() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void CustomizeViewPosRot(FVector &relPos, FRotator &relRot);

    void Setup(AEPlayerController *epc, const FstHackedDevice *hd, const UBOOL &bAddDiffLevel);
    void UpdatePart(AEGameplayObject **part, AActor *partBase, const BYTE &val,
        const FVector &pos = FVector(0, 0, 0), const FRotator &rot = FRotator(0, 0, 0));
    void UpdateScannedIP(const UBOOL &bInit = 0);
    void UpdateBitsetIP(const UBOOL &bInit = 0);
    void UpdateProgressBar();
    void UpdateBitsetBox(const UBOOL &bInit);
    INT GetNewSelection(const UBOOL &bUp, const UBOOL &bAuto = 0);
    INT GetNewBit(const UBOOL &bLeft);
    FLOAT GetProgress() const
    {
        FLOAT Total = CurrentHackInfo.fDuration * CurrentHackInfo.fUpdateStep;
        return (Total - fCurrentDuration * CurrentHackInfo.fUpdateStep - fUpdateElapsedTime) / Total;
    }
    UBOOL IsAbortable() const { return GetProgress() > 1.0f - CurrentHackInfo.fAbortRange; }  // 0x2f3650
    void SetHackingResult(const eHackingResult &res, UBOOL bCallPost = 1);
    void LockBit();
    eHackPart GetEnumPart(const INT &bit, INT c) const
    {
        return (eHackPart)ColumnNumbers(c).EnumBit(bit);
    }
    TCHAR *GetEnumString(const INT &bit, INT c) const;

    // Events that the scripts define.
    void eventPlayHackFailure()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_PlayHackFailure), 0);
    }

    DECLARE_LAZY_CLASS_IN(AEHackingGameplay, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_HACKING_GAMEPLAY_H
