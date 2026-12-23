// versus_game_service_subsystem_destructors.cpp -- UGameServiceSubsystem::~UGameServiceSubsystem
//
// The destructor runs UObject::ConditionalDestroy before the members and the parent class
// are destroyed.
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_object.h"
#include "versus_unreal_subsystem.h"
#include "versus_ltcg.h"
#include "versus_memory_operators.h"

// The second parent of the class below: an interface whose vtable pointer sits at 0x28.
class UnkType_2FFF38 {
public:
    virtual void VirtualSlot0() = 0;
};

// The class whose vtables are at RVA 0x2fff40 and, for the interface at 0x28, RVA 0x2fff38:
// 0x2c bytes. The parent of UGameServiceSubsystem; its destructor is at RVA 0x16a9f0.
class UnkType_2FFF40 : public USubsystem, public UnkType_2FFF38 {
public:
    virtual ~UnkType_2FFF40();
    virtual void VirtualSlot0();
};

// Elements of the three arrays. The array destructors at RVA 0x170640 and 0x1706e0 remove
// elements of 0x414 and 0x44 bytes; the one at RVA 0x170550 destroys its elements through
// the helper at RVA 0x1705c0, and their size is not known.
struct UnkType_1705C0;
struct UnkType_414 { BYTE unk_0[0x414]; };
struct UnkType_44 { BYTE unk_0[0x44]; };

// FAKEMATCH: stands for a TArray<T> member whose destructor has a link-time calling
// convention, `this` on the stack. Unlike TArrayLtcg in versus_ltcg.h it passes `this`
// without a local copy: retail loads these three pointers through EAX, ECX and EDX in turn.
template<class T> class TArrayStackThis {
public:
    T  *Data;
    INT ArrayNum;
    INT ArrayMax;
    ~TArrayStackThis();
};

template<class T> void __stdcall StackThisArrayDestructor(TArrayStackThis<T> *Array);

// TArrayStackThis::~TArrayStackThis
template<class T> inline TArrayStackThis<T>::~TArrayStackThis()
{
    StackThisArrayDestructor(this);
}

// GameService.GameServiceSubsystem. The constructor at RVA 0x16b6d0 writes members through
// offset 0x9d.
class UGameServiceSubsystem : public UnkType_2FFF40 {
public:
    virtual ~UGameServiceSubsystem();

    BYTE                            unk_2c[0x8];
    TArrayStackThis<UnkType_1705C0> unk_34;
    INT                             unk_40;
    INT                             unk_44;
    TArrayStackThis<UnkType_414>    unk_48;
    BYTE                            unk_54[0x4];
    FString                         unk_58;
    FString                         unk_64;
    FString                         unk_70;
    TArrayStackThis<UnkType_44>     unk_7c;
    BYTE                            unk_88[0x18];
};

// UGameServiceSubsystem::~UGameServiceSubsystem
UGameServiceSubsystem::~UGameServiceSubsystem()
{
    ConditionalDestroy();
}
