// versus_splayercontroller_replication_list.cpp -- the replication list of ASPlayerController
#include "versus_replication_helpers.h"

// The flag of a class whose C++ code builds its replication list.
enum { CLASS_NativeReplication = 0x800 };

// UClass::ClassFlags, at 0x88; the shared class leaves that range unnamed.
inline DWORD GetClassFlags(UClass *Class)
{
    return *(DWORD *)&Class->unk_30[0x88 - 0x30];
}

inline UBOOL NEQ(BITFIELD A, BITFIELD B, UPackageMap *, UActorChannel *)
{
    return A != B;
}

class ASBasePawn;
class ASInteractionManager;

// SBase.SPlayerController; only the members its replication list reads are named.
class ASPlayerController : public APlayerController {
public:
    BYTE        unk_604[0x774 - 0x604];
    ASBasePawn *SBPawn;
    ASBasePawn *TargetPawn;
    ASBasePawn *SpecTarget;
    BYTE        SPawnType;
    BYTE        unk_781[0x794 - 0x781];
    ASInteractionManager *IManager;
    BYTE        unk_798[0x8bc - 0x798];
    FRotator    MyDesiredRotation;
    BYTE        unk_8c8[0xbd4 - 0x8c8];
    INT         NbBasicMineInMapIOwn;
    INT         NbTrapMineInMapIOwn;
    BYTE        unk_bdc[0xc38 - 0xbdc];
    BITFIELD    bQuickTurn : 1;
    BITFIELD    bAlreadyReceivedEventTopSynchro : 1;
    BITFIELD    bCanListenSpyBulletedGuy : 1;
    BITFIELD    bCanTalkToGuy : 1;
    BITFIELD    unk_c38_4 : 28;
    BITFIELD    unk_c3c_0 : 14;
    BITFIELD    bNewProfile : 1;
    BITFIELD    unk_c3c_15 : 13;
    BITFIELD    bShootedPawn : 1;
    BITFIELD    unk_c3c_29 : 3;
    BITFIELD    MuteInitialized : 1;
    BITFIELD    bForceReplicationForSpecTarget : 1;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
};

// ASPlayerController::GetOptimizedRepList
INT *ASPlayerController::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                             UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = APlayerController::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if ((GetClassFlags(StaticClass()) & CLASS_NativeReplication) && Role == ROLE_Authority) {
        DOREP(ASPlayerController, NbBasicMineInMapIOwn);
        DOREP(ASPlayerController, NbTrapMineInMapIOwn);
        DOREP(ASPlayerController, bQuickTurn);
        DOREP(ASPlayerController, SBPawn);
        DOREP(ASPlayerController, SPawnType);
        if (bForceReplicationForSpecTarget) {
            static UProperty *Property_SpecTarget = FindObjectFast<UProperty>(
                ASPlayerController::StaticClass(), NAME_None, NAME_None, NAME_SpecTarget, 0);
            *Ptr++ = Property_SpecTarget->RepIndex;
            bForceReplicationForSpecTarget = 0;
        } else {
            DOREP(ASPlayerController, SpecTarget);
        }
        DOREP(ASPlayerController, bNewProfile);
        DOREP(ASPlayerController, bCanTalkToGuy);
        DOREP(ASPlayerController, bCanListenSpyBulletedGuy);
        if (bNetInitial) {
            DOREP(ASPlayerController, MyDesiredRotation);
        }
        DOREP(ASPlayerController, IManager);
        DOREP(ASPlayerController, bShootedPawn);
    }
    return Ptr;
}
