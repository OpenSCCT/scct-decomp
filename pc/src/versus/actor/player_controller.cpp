// Work item 0325: Versus RVA 0x8fc90 (APlayerReplicationInfo vtable slot 36).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/stock_class_objects.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "replication_info.h"
#include "../net/net_driver.h"
#include "../object/uclass.h"

class UFunction;

// Engine classes reached by offset. Names follow UE2 (Level at 0x1a0, XLevel at
// 0x1a4, ULevel NetDriver/Engine, UClient Viewports, UViewport Actor); the
// Versus offsets are inferred, not confirmed by symbols.
struct APlayerController_ { BYTE unk_0[0x388]; APlayerReplicationInfo *PlayerReplicationInfo; };
class UViewport { public: BYTE unk_0[0x30]; APlayerController_ *Actor; };
class UClient { public: BYTE unk_0[0x2c]; TArray<UViewport *> Viewports; };
class UEngine { public: BYTE unk_0[0x30]; UClient *Client; };
class ULevel { public: BYTE unk_0[0xec]; UNetDriver *NetDriver; UEngine *Engine; };

inline int APlayerReplicationInfo::IsLocalPlayerPRI()
{
    return XLevel->Engine->Client->Viewports(0)->Actor->PlayerReplicationInfo == this;
}

void APlayerReplicationInfo::PostNetReceive(FActorStateRecord *Old)
{
    AActor::PostNetReceive(Old);
    if (Level->NetMode == 3) {
        if (GetLevel()->NetDriver && IsLocalPlayerPRI())
            Ping += (INT)(-0.5 * (GetLevel()->NetDriver->ServerConnection->AverageFrameTime * 1000.0));
        if (Ping < 0)
            Ping = 0;
        if (PreviousName != PlayerName) {
            FString &Old = OldName;
            Old = PreviousName;
            PreviousName = PlayerName;
            ProcessEvent(FindFunctionChecked(NAME_ClientNameChange), 0);
        }
        if (CharacterName != OldCharacterName) {
            OldCharacterName = CharacterName;
            ProcessEvent(FindFunctionChecked(NAME_UpdateCharacter), 0);
        }
    }
}

// ---------------------------------------------------------------------------
// RVA 0x8fdb0: link-time-optimised (this in ESI, the argument in EAX).
// Neutral names: the two classes are known only by their offsets. The item
// keeps a back pointer at 0x30 to its owner; the owner keeps the item at 0x4a4.
// 0x10cbc930 is a class's static UClass object, tested with the inline UE2 IsA.

class UObjectHdr {
public:
    void *VTable; BYTE unk_4[0x24 - 4];
    UClass *Class;                    // 0x24
};

class UnnamedOwner_8fdb0;
class UnnamedItem_8fdb0 : public UObjectHdr {
public:
    BYTE unk_28[0x30 - 0x28];
    UnnamedOwner_8fdb0 *Owner;        // 0x30
    int IsA(UClass *SomeBase)
    {
        for (UClass *C = Class; C; C = C->GetSuperClass())
            if (C == SomeBase)
                return 1;
        return 0;
    }
};

class UnnamedOwner_8fdb0 : public UObject {
public:
    BYTE unk_28[0x4a4 - 0x28];
    UnnamedItem_8fdb0 *Item;          // 0x4a4
    void SetItem(UnnamedItem_8fdb0 *NewItem);
};

void UnnamedOwner_8fdb0::SetItem(UnnamedItem_8fdb0 *NewItem)
{
    if (NewItem->Owner)
        NewItem->Owner->Item = 0;
    Item = NewItem;
    NewItem->Owner = this;
    if (NewItem->IsA(&UViewport_PrivateStaticClass))
        ProcessEvent(FindFunctionChecked(NAME_InitInputSystem), 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_8fdb0(UnnamedOwner_8fdb0 *O, UnnamedItem_8fdb0 *A) { O->SetItem(A); }
