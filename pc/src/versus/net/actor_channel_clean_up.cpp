// actor_channel_clean_up.cpp -- UActorChannel::Destroy (0xe07e0)
// LTCG unit: callees take link-time conventions (0xdfb30 node in EDX,
// ExitProperties Class in EAX / Data in EDI, RemoveItem array in EDI,
// DestroyActor level on the stack). Check with try_ltcg.py.
// Field offsets come from the retail code; UE2 names where the shape agrees.
#include "../build.h"
#include "../../unreal_types.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../actor/net_role.h"
#include "../actor/actor.h"
#include "net_driver.h"
#include "channels.h"
#include "../object/property_base.h"
#include "../object/uclass.h"

// RVA 0x179a0 (published in object/object_lookup.cpp); defined here only so
// the link gives it its retail register convention.
__declspec(noinline) void UObject::ExitProperties(BYTE *Data, UClass *Class)
{
    for (UProperty *P = Class->ConstructorLink; P; P = P->ConstructorLinkNext)
        P->DestroyValue(Data + P->Offset);
}

// RVA 0x10a0bd60 (array in EDI, item by reference on the stack).
template<class T> __declspec(noinline) INT TArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            FArray::Remove(Index--, 1, sizeof(T));
    return OriginalNum - ArrayNum;
}

class ULevel;
// RVA 0x21a790: ULevel::DestroyActor; its link-time convention takes the level
// on the stack with the arguments (declared __stdcall since the body is elsewhere).
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
UBOOL __stdcall ULevel_DestroyActor(ULevel *Level, AActor *Actor, UBOOL bNetForce);

// The replicated fields of the actor's class, as far as this file reads them.
class FClassNetCache
{
public:
    INT unk_0[2];
    UClass *Class;                          // +0x08
};

// RVA 0xdfb30 (channel in EDX); body as recovered for work item 0177.
__declspec(noinline) UBOOL RelinkNode_dfb30(UActorChannel *Node)
{
    UNetConnection *Link = Node->Connection;
    if (Link && (Link->ObjectFlags & 2))
    {
        Node->ObjectFlags &= ~0x800000;
        if (Link->Index != -1 && !(Link->ObjectFlags & 0x800000))
        {
            Link->ObjectFlags = (Link->ObjectFlags & 0x7f7fffff) | 0x800000;
            Link->Destroy();
            return 1;
        }
        Node->ObjectFlags |= 0x800000;
    }
    return 0;
}

// UActorChannel::Destroy, virtual function 9
void UActorChannel::Destroy()
{
    if (RelinkNode_dfb30(this))
        return;

    SetClosingFlag();

    // Destroy Recent properties.
    if (Recent.Num())
        UObject::ExitProperties(&Recent(0), ActorClassCache->Class);

    // If we're the client, destroy this actor.
    if (Connection->Driver->ServerConnection)
    {
        if (Actor)
        {
            if (Actor->bTearOff)
            {
                Actor->Role = ROLE_Authority;
                Actor->RemoteRole = ROLE_None;
            }
            else if (!Actor->bNetTemporary)
                ULevel_DestroyActor(Actor->XLevel, Actor, 1);
        }
    }
    else if (Actor && !OpenAcked)
    {
        // Resend temporary actors if nak'd.
        Connection->SentTemporaries.RemoveItem(Actor);
    }

    UChannel::Destroy();
}

// Scaffolding for the link, not part of the unit.
// The function is reached through the vtable, which the constructor brings in.
void Escape(void *);
void Driver_e07e0(UActorChannel *C)
{
    C->UActorChannel::UActorChannel();
    Escape(C);
}
