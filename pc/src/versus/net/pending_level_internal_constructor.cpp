/* Item 0398: RVA 0xa7ba0 (InternalConstructor of an unidentified UObject
   subclass) and RVA 0xa7c00 (its base class constructor). Both were compiled
   with VC7.0 /GL and linked with /LTCG. The classes are unidentified, so
   neutral names are used. */
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_destroy.h"

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Mem) { return Mem; }
inline void operator delete(void *, EInternal *) {}

/* Secondary interface base at +0x28. */
class FUnnamedInterface_a7c00 {
public:
    virtual void VirtualSlot0();
};

template <class T> class TTransArray : public TArray<T> {
public:
    UObject *Owner;
    TTransArray(UObject *InOwner, INT InNum = 0) : TArray<T>(InNum), Owner(InOwner) {}
    ~TTransArray() {}
};

/* Member at +0xf4, constructed out of line (RVA 0xa33490). Its constructor
   takes an optional name, passed as NULL here. */
class FUnnamedMember_a33490 {
public:
    FUnnamedMember_a33490(const TCHAR *InName);
    FString Name0;
    FString Name1;
    DWORD Value18;
    FString Name2;
    TArray<INT> Array28;
    FString Name3;
    DWORD Value40;
    DWORD unk_44[(0x54 - 0x44) / 4];
};

class UnnamedClass_a7c00 : public UObject, public FUnnamedInterface_a7c00 {
public:
    TTransArray<INT> List0;
    TTransArray<INT> List1;
    TTransArray<INT> List2;
    TTransArray<INT> List3;
    TTransArray<INT> List4;
    TTransArray<INT> List5;
    TTransArray<INT> List6;
    TTransArray<INT> List7;
    TTransArray<INT> List8;
    TTransArray<INT> List9;
    TTransArray<INT> List10;
    TTransArray<INT> List11;
    DWORD Unknown_ec;
    DWORD Unknown_f0;
    FUnnamedMember_a33490 Member_f4;
    UnnamedClass_a7c00();
    void VirtualSlot1();
};

UnnamedClass_a7c00::UnnamedClass_a7c00()
: List0(this), List1(this), List2(this), List3(this), List4(this), List5(this), List6(this), List7(this), List8(this), List9(this), List10(this), List11(this), Member_f4(0)
{
}

/* Intermediate class: its vtable stores are dead and vanish. */
class UnnamedClass_a7ba0_Base : public UnnamedClass_a7c00 {
public:
    TArray<INT> Items;
    void VirtualSlot1();
};

class UnnamedClass_a7ba0 : public UnnamedClass_a7ba0_Base {
public:
    void VirtualSlot1();
    UnnamedClass_a7ba0() {}
    static void InternalConstructor(void *X) { new ((EInternal *)X) UnnamedClass_a7ba0(); }
};

/* Scaffolding for the link, not part of the unit: a stand-in body for the
   out-of-line member constructor at RVA 0xa33490 so the linker gives it the
   retail calling convention. */
extern DWORD GUnnamed_c922ac;
extern const TCHAR Text_ca7780[];
extern const TCHAR Text_ca77bc[];
extern const TCHAR Text_ca77a4[];
extern const TCHAR Text_ca77c8[];
FUnnamedMember_a33490::FUnnamedMember_a33490(const TCHAR *InName)
: Name0(Text_ca7780), Name1(Text_ca77bc), Value18(GUnnamed_c922ac),
  Name2(InName ? FString(InName) : FString(Text_ca77a4)), Name3(Text_ca77c8), Value40(1)
{
}

typedef void (*FCtor)(void *);
FCtor Driver_a7ba0() { return &UnnamedClass_a7ba0::InternalConstructor; }
