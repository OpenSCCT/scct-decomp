// versus_emitter_projectors.cpp -- the projectors that touch an emitter's particles
#include "versus_build.h"
#include "unreal_types.h"
#include "unreal_name.h"
#include "unreal_math.h"

struct FMemStack {
    struct FTaggedMemory {
        FTaggedMemory *Next;
        INT DataSize;
        BYTE Data[1];
    };

    BYTE *Top;
    BYTE *End;
    INT DefaultChunkSize;
    FTaggedMemory *TopChunk;

    static FTaggedMemory *UnusedChunks;

    void FreeChunks(FTaggedMemory *NewTopChunk);            // RVA 0x57830
};
extern FMemStack GMem;

// The position of a memory stack at one moment.
class FMemMark {
public:
    FMemMark(FMemStack &InMem)
    {
        Mem = &InMem;
        Top = Mem->Top;
        SavedChunk = Mem->TopChunk;
    }
    void Pop()
    {
        if (SavedChunk != Mem->TopChunk)
            Mem->FreeChunks(SavedChunk);
        Mem->Top = Top;
    }

private:
    FMemStack *Mem;
    BYTE *Top;
    FMemStack::FTaggedMemory *SavedChunk;
};

class UObject {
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

    UBOOL IsA(class UClass *SomeBase) const;

    BYTE unk_4[0x24 - 0x4];
    UClass *Class;
};

class UClass : public UObject {
public:
    UClass *SuperField;

    UClass *GetSuperClass() const { return SuperField; }
};

// UObject::IsA: whether the object's class is SomeBase or derives from it
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->GetSuperClass())
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

inline INT Clamp(INT Value, INT Min, INT Max) { return Value < Min ? Min : Value < Max ? Value : Max; }

struct FBox {
    FVector Min;
    FVector Max;

    FVector GetExtent() const { return (Max - Min) * 0.5f; }
};

struct FCheckResult {
    FCheckResult *Next;
    class AActor *Actor;
};

class FCollisionOctree {
public:
    FCheckResult *ActorPointCheck(FMemStack &Mem, const FVector &Location, const FVector &Extent,
        DWORD TraceFlags, DWORD ExtraNodeFlags, UBOOL bSingleResult);   // RVA 0x11a0a0
};

class ULevel : public UObject {
public:
    BYTE unk_28[0x3a48 - 0x28];
    FCollisionOctree *Hash;
};

class ALevelInfo : public UObject {
public:
    BYTE unk_28[0x1a4 - 0x28];
    ULevel *XLevel;
};

class UParticleMaterial : public UObject {
public:
    BYTE unk_28[0x78 - 0x28];
    INT NumProjectors;
};

class AActor : public UObject {
public:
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
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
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
    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0x1a0 - 0x8c];
    ALevelInfo *Level;
    BYTE unk_1a4[0x2bc - 0x1a4];
    FName Tag;
    BYTE unk_2c0[0x2f8 - 0x2c0];
};

class AProjector : public AActor {
public:
    static UClass PrivateStaticClass;

    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual void VirtualSlot80();
    virtual void VirtualSlot81();
    virtual void ProjectOnParticles(UParticleMaterial *Material, INT Index);    // slot 82

    BYTE unk_2f8[0x470 - 0x2f8];
    FName ProjectTag;
    BYTE unk_474[0x478 - 0x474];
    DWORD bProjectBSP : 1;
    DWORD bProjectTerrain : 1;
    DWORD bProjectStaticMesh : 1;
    DWORD bProjectParticles : 1;
};

class AEmitter : public AActor {
public:
    virtual void Initialize();                              // slot 78
    virtual INT UpdateProjectors();                         // slot 79

    BYTE unk_2f8[0x32c - 0x2f8];
    FBox BoundingBox;
    BYTE unk_344[0x35c - 0x344];
    UParticleMaterial *ParticleMaterial;
};

// AEmitter::UpdateProjectors
INT AEmitter::UpdateProjectors()
{
    INT Count = 0;
    FCollisionOctree *Hash = Level->XLevel->Hash;
    if (Hash) {
        FMemMark Mark(GMem);
        for (FCheckResult *Hit = Hash->ActorPointCheck(GMem, Location, BoundingBox.GetExtent(),
                 0x4000, 0, 0); Hit; Hit = Hit->Next) {
            AProjector *Projector = (AProjector *)Hit->Actor;
            if (Projector && Projector->IsA(&AProjector::PrivateStaticClass)
                && Projector->bProjectParticles
                && (Projector->ProjectTag == NAME_None || Tag == Projector->ProjectTag)) {
                Projector->ProjectOnParticles(ParticleMaterial, Count);
                Count++;
            }
        }
        Mark.Pop();
    }
    ParticleMaterial->NumProjectors = Clamp(Count, 0, 4);
    return ParticleMaterial->NumProjectors;
}

// Scaffolding for the link, not part of the unit.
void FMemStack::FreeChunks(FTaggedMemory *NewTopChunk)
{
    while (TopChunk != NewTopChunk) {
        FTaggedMemory *RemoveChunk = TopChunk;
        TopChunk = TopChunk->Next;
        RemoveChunk->Next = UnusedChunks;
        UnusedChunks = RemoveChunk;
    }
    if (TopChunk) {
        Top = TopChunk->Data;
        End = Top + TopChunk->DataSize;
    } else {
        Top = 0;
        End = 0;
    }
}
void Escape(void *);
void Driver_FreeChunks(FMemStack *Mem, FMemStack::FTaggedMemory *Chunk)
{
    Escape(&FMemStack::UnusedChunks);
    Escape(&GMem);
    Mem[0].FreeChunks(Chunk);
    Mem[1].FreeChunks(Chunk);
}
