// Work item 0322: AActor virtuals and helpers, RVA 0x8ee50-0x8f004.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/qword.h"
#include "actor.h"
#include "../script/frame.h"

// UE2 Core template.
template<class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }

// UE2 FStateFrame: probe mask lives at +0x1c.
#pragma pack(push, 4)
#pragma pack(pop)

class UFunction;

// Object at AActor+0x1bc (unnamed; FUN_109df4e0 is a thiscall on it).
class UnnamedHelper_1bc
{
public:
    class UnnamedTarget *Lookup(AActor *Actor);
};

class UnnamedTarget
{
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(FLOAT DeltaTime);
};

// Object at AActor+0x1d4 (unnamed; vtable slots 0x94, 0xcc, 0xf8 used here).
class UnnamedObject_1d4
{
public:
    virtual void V00();
    virtual void V04();
    virtual void V08();
    virtual void V0c();
    virtual void V10();
    virtual void V14();
    virtual void V18();
    virtual void V1c();
    virtual void V20();
    virtual void V24();
    virtual void V28();
    virtual void V2c();
    virtual void V30();
    virtual void V34();
    virtual void V38();
    virtual void V3c();
    virtual void V40();
    virtual void V44();
    virtual void V48();
    virtual void V4c();
    virtual void V50();
    virtual void V54();
    virtual void V58();
    virtual void V5c();
    virtual void V60();
    virtual void V64();
    virtual void V68();
    virtual void V6c();
    virtual void V70();
    virtual void V74();
    virtual void V78();
    virtual void V7c();
    virtual void V80();
    virtual void V84();
    virtual void V88();
    virtual void V8c();
    virtual void V90();
    virtual void SetParams94(INT A, DWORD B, FLOAT C, FLOAT D, INT E, INT F, INT G, INT H);
    virtual void V98();
    virtual void V9c();
    virtual void Va0();
    virtual void Va4();
    virtual void Va8();
    virtual void Vac();
    virtual void Vb0();
    virtual void Vb4();
    virtual void Vb8();
    virtual void Vbc();
    virtual void Vc0();
    virtual void Vc4();
    virtual void Vc8();
    virtual INT Query_cc(INT A);
    virtual void Vd0();
    virtual void Vd4();
    virtual void Vd8();
    virtual void Vdc();
    virtual void Ve0();
    virtual void Ve4();
    virtual void Ve8();
    virtual void Vec();
    virtual void Vf0();
    virtual void Vf4();
    virtual void SetValue_f8(INT A, FLOAT B, INT C);
};

class UMaterial;

// RVA 0x8ef30, AActor vtable slot 49 (unnamed).
void AActor::UpdateAnimation(FLOAT DeltaTime)
{
    if (Mesh)
        ((UnnamedHelper_1bc *)Mesh)->Lookup(this)->V90(DeltaTime);
}

// RVA 0x8ef50, AActor vtable slot 48: probe event for name index 0x144.
struct Probe144_Parms
{
    INT A;
};

void AActor::eventAnimEnd(INT A)
{
    if (!StateFrame || (StateFrame->ProbeMask & ((QWORD)1 << 24)))
    {
        Probe144_Parms Parms;
        Parms.A = A;
        ProcessEvent(FindFunctionChecked(FName(NAME_AnimEnd)), &Parms);
    }
}

// RVA 0x8efa0, AActor vtable slot 38.
UMaterial *AActor::GetSkin(INT Index)
{
    if (Index < Skins.Num())
        return Skins(Index);
    return 0;
}

// RVA 0x8efc0, AActor vtable slot 27 (unnamed).
FLOAT AActor::GetNetPriority(AActor *Sent, FLOAT Time, FLOAT Lag)
{
    if (bAlwaysRelevant)
    {
        return Min(NetUpdateFrequency * 0.1f, 1.0f) * NetPriority * Time;
    }
    return Time * NetPriority;
}

// RVA 0x8ee50 (LTCG: this in ESI). Pushes the packed settings at +0x2a8 into
// the object at +0x1d4. Unnamed.
void AActor::PlayReplicatedAnim()
{
    ((UnnamedHelper_1bc *)Mesh)->Lookup(this);
    ((UnnamedObject_1d4 *)MeshInstance)->SetParams94(0, SimAnim.AnimSequence.GetIndex(),
        (SimAnim.AnimRate - 124.0f) * (1.0f / 31.0f),
        SimAnim.TweenRate * 0.25f,
        SimAnim.AnimLoop & ~0x80, 0, 0, 0);
    ((UnnamedObject_1d4 *)MeshInstance)->SetValue_f8(0, (SimAnim.AnimFrame - 127.0f) * (1.0f / 127.0f), 0);
}

// RVA 0x8ef00 (LTCG: this in ESI). Unnamed.
UBOOL AActor::IsAnimating(INT A) const
{
    if (DrawType == 2 && Mesh)
    {
        ((UnnamedHelper_1bc *)Mesh)->Lookup((AActor *)this);
        return ((UnnamedObject_1d4 *)MeshInstance)->Query_cc(A);
    }
    return 0;
}

// Scaffolding for the LTCG link, not part of the unit.
void Driver_8ee50(AActor *A) { A->PlayReplicatedAnim(); }
INT Driver_8ef00(AActor *A, AActor *B, AActor *C, AActor *D, INT X) { return A->IsAnimating(X) + B->IsAnimating(0x16) + C->IsAnimating(X + 1) + D->IsAnimating(3); }
