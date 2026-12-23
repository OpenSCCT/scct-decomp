// Work item 0189: AESBPatchActor / AESoftBodyActor methods, RVA 0xe1ee0-0xe2027.
// The object held at +0x2f8 is the soft-body simulation object; its class is
// not recovered, so it is named USoftBodyObject_e1ee0 (neutral name).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/output_device.h"
#include "../math/core_math.h"



struct FFrame;

class UObject {
public:
    virtual void VirtualSlot0();
};
typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];

struct FFrame : public FOutputDevice {
    void *Node;
    UObject *Object;
    BYTE *Code;
    BYTE *Locals;
    void Step(UObject *Context, void *const Result)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

// Neutral name: class of the object at AESBPatchActor+0x2f8.
class USoftBodyObject_e1ee0 {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void Update();                         // +0x84
    virtual void VirtualSlot34();
    virtual void Notify(INT A, INT B);             // +0x8c
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void BulletHit(const FVector &Location); // +0xc8
};

struct FLevelInfoPart_e1f10 {
    BYTE unk_0[0xf0];
    struct { BYTE unk_0[0x2c]; void *Result; } *Info;
};

class AActor : public UObject {
public:
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void PostLoad();                       // slot 16
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void Slot29(INT A, INT B);             // slot 29
    virtual void Slot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void Slot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void *Slot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void Build(const TCHAR *Reason);       // slot 78, +0x138

    BYTE unk_4[0x1a4 - 4];
    FLevelInfoPart_e1f10 *Level;                   // +0x1a4
    BYTE unk_1a8[0x2f8 - 0x1a8];
};

class AESBPatchActor : public AActor {
public:
    USoftBodyObject_e1ee0 *SoftBody;               // +0x2f8

    virtual void Slot29(INT A, INT B);
    virtual void *Slot44();
    virtual void PostLoad();
    virtual void Slot30();
    virtual void Slot34();
};

class AESoftBodyActor : public AESBPatchActor {
public:
    void execSBBulletHit(FFrame &Stack, void *const Result);
};

// 0xe1ee0
void AESBPatchActor::Slot29(INT A, INT B)
{
    if (SoftBody)
        SoftBody->Notify(B, A);
    AActor::Slot29(A, B);
}

// 0xe1f10
void *AESBPatchActor::Slot44()
{
    if (SoftBody)
        return SoftBody;
    if (Level->Info)
        return Level->Info->Result;
    return 0;
}

// 0xe1f60
void AESBPatchActor::PostLoad()
{
    AActor::PostLoad();
    if (!SoftBody)
        Build(L"BUILD");
    SoftBody->Update();
}

// 0xe1f90
void AESBPatchActor::Slot30()
{
    if (!SoftBody)
        Build(L"BUILD");
    SoftBody->Update();
}

// 0xe1fc0
void AESBPatchActor::Slot34()
{
    Build(L"BUILD");
    SoftBody->Update();
}

// 0xe1fe0
void AESoftBodyActor::execSBBulletHit(FFrame &Stack, void *const Result)
{
    FVector HitLocation;
    Stack.Step(Stack.Object, &HitLocation);
    Stack.Code++;
    if (SoftBody)
        SoftBody->BulletHit(HitLocation);
}
