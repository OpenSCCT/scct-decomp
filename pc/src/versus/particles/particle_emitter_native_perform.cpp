// Work item 0306: ASecurity::execNativePerform and three particle-emitter
// virtuals (Engine). Layouts are recovered from the retail code only; field
// names follow Unreal Engine 2 (UT2004 UnParticleSystem) where the shape fits.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/output_device.h"
#include "../math/core_math.h"


extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

inline FLOAT FVector::GetMax() const { return Max(Max(X, Y), Z); }

inline FLOAT FRange::GetMax() const { return ::Max(Min, Max); }

__forceinline FLOAT FRangeVector::GetMax() const { return ::Max(::Max(X.GetMax(), Y.GetMax()), Z.GetMax()); }

class FString {
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FString();
};

struct FFrame;
class UObject {
public:
    virtual ~UObject();
};
typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];

struct FFrame : public FOutputDevice {
    void *Node;
    UObject *Object;
    BYTE *Code;
    void Step(UObject *Context, void *const Result)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

class ASecurity : public UObject {
public:
    void execNativePerform(FFrame &Stack, void *const Result);
};

// native function NativePerform(int SecType, string Param1, string Param2);
// The Versus body is empty.
void ASecurity::execNativePerform(FFrame &Stack, void *const Result)
{
    INT SecType = 0;
    Stack.Step(Stack.Object, &SecType);
    FString Param1;
    Stack.Step(Stack.Object, &Param1);
    FString Param2;
    Stack.Step(Stack.Object, &Param2);
    Stack.Code++;
}

class UStaticMesh {
public:
    BYTE unk_0[0x28];
    FBox BoundingBox;
};

class AActor {
public:
    BYTE unk_0[0xbc];
    FVector Velocity; // 0xbc (name inferred)
};

class UParticleEmitter : public UObject {
public:
    // vtable slots 1..15 (neutral)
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
    virtual void Reinitialize_80ba0();               // slot 16, neutral name
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void Initialize(INT InMaxParticles);     // slot 22 (+0x58)
    virtual void CleanUp();                          // slot 23 (+0x5c)
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual INT UpdateParticles(FLOAT DeltaTime);    // slot 29

    BYTE unk_4[0x34 - 0x04];
    FVector ExtentMultiplier;    // 0x34
    BYTE unk_40[0x90 - 0x40];
    FVector RealExtentMultiplier; // 0x90
    BYTE unk_9c[0xc0 - 0x9c];
    FBox BoundingBox;            // 0xc0
    BYTE unk_d8[0x150 - 0xd8];
    INT MaxParticles;            // 0x150
    BYTE unk_154[0x1e0 - 0x154];
    DWORD Flags1e0 : 7;
    DWORD ResetFlag : 1;         // 0x1e0 bit 7 (neutral name)
    DWORD Flags1e0b : 19;
    DWORD UniformSize : 1;       // 0x1e0 bit 27
    DWORD Flags1e0c : 4;
    BYTE unk_1e4[0x294 - 0x1e4];
    FRangeVector StartSizeRange; // 0x294
    BYTE unk_2ac[0x39c - 0x2ac];
    AActor *Owner39c;            // 0x39c (neutral name)
    BYTE unk_3a0[0x3a8 - 0x3a0];
    INT MaxActiveParticles;      // 0x3a8
    BYTE unk_3ac[0x3d8 - 0x3ac];
    FLOAT Scale3d8;              // 0x3d8 (neutral name)
};

class UMeshEmitter : public UParticleEmitter {
public:
    BYTE unk_3dc[0x3e8 - 0x3dc];
    FVector MeshExtent;          // 0x3e8
    UStaticMesh *StaticMesh;     // 0x3f4

    void Initialize(INT InMaxParticles);
    INT UpdateParticles(FLOAT DeltaTime);
};

void UParticleEmitter::Reinitialize_80ba0()
{
    if (MaxActiveParticles != MaxParticles || ResetFlag) {
        CleanUp();
        Initialize(MaxParticles);
    }
    CleanUp();
    Initialize(MaxParticles);
}

void UMeshEmitter::Initialize(INT InMaxParticles)
{
    UParticleEmitter::Initialize(InMaxParticles);
    if (StaticMesh) {
        MeshExtent.X = Max(StaticMesh->BoundingBox.Min.X, StaticMesh->BoundingBox.Max.X);
        MeshExtent.Y = Max(StaticMesh->BoundingBox.Min.Y, StaticMesh->BoundingBox.Max.Y);
        MeshExtent.Z = Max(StaticMesh->BoundingBox.Min.Z, StaticMesh->BoundingBox.Max.Z);
        MeshExtent -= StaticMesh->BoundingBox.GetCenter();
    }
    RealExtentMultiplier = MeshExtent * ExtentMultiplier;
}

// FBox::ExpandBy (0x81a70) belongs to the next work item; it is defined here so
// the LTCG link gives it retail's register convention (this in EAX, result in ECX).
// Neutral names: two engine vectors the box constructor seeds itself from.
extern FVector *GUnnamed_10ccacc4;
FBox::FBox(const FVector &A, const FVector &B) : Min(A), Max(B)
{
    Min = *GUnnamed_10ccacc4;
    Max = GMath_Zero;
    *this += A;
    *this += B;
}

FBox FBox::ExpandBy(FLOAT W) const
{
    return FBox(Min - FVector(W, W, W), Max + FVector(W, W, W));
}

INT UMeshEmitter::UpdateParticles(FLOAT DeltaTime)
{
    INT Result = UParticleEmitter::UpdateParticles(DeltaTime);
    if (BoundingBox.Min.X - BoundingBox.Max.X != 0.f) {
        FLOAT Scale = Scale3d8;
        FLOAT Size = (UniformSize ? StartSizeRange.X.GetMax() : StartSizeRange.GetMax()) * Scale;
        BoundingBox = BoundingBox.ExpandBy(MeshExtent.GetMax() * Size * 2.f);
        if (Owner39c)
            BoundingBox = BoundingBox.ExpandBy(Owner39c->Velocity.Size() * Size);
    }
    return Result;
}

// Scaffolding for the LTCG link, not part of the unit.
void Escape(void *);
INT Driver_80d20(UMeshEmitter *E, FLOAT D) { return E->UpdateParticles(D); }
void Driver_80bf0(UMeshEmitter *E, INT N) { E->Initialize(N); }
void Driver_80ad0(ASecurity *S, FFrame &F, void *R) { S->execNativePerform(F, R); }
