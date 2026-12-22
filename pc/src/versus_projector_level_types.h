// versus_projector_level_types.h -- what a projector reaches when it attaches to the level
//
// Members and offsets come from the Projector, LevelInfo and Actor script classes in the retail
// packages and from the functions that include this header. Classes hold only what those
// functions read. They match versus_projector_attach_types.h but for the vectors' and rotators' copy
// constructors, which show where a function takes one by value.
#ifndef VERSUS_PROJECTOR_LEVEL_TYPES_H
#define VERSUS_PROJECTOR_LEVEL_TYPES_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef double DOUBLE;

#define NULL 0
#define TEXT(Text) L##Text

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;
inline void *operator new(UINT Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void operator delete(void *Memory) { GMalloc->Free(Memory); }

class FArray {
public:
    void Remove(INT Index, INT Count, INT ElementSize);     // RVA 0x119c0

protected:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    INT AddItem(const T &Item);                             // RVA 0x1efa0
    INT RemoveItem(const T &Item);                          // RVA 0x10bd60
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

struct FRotator {
    FVector Vector();                                       // RVA 0x41330

    INT Pitch, Yaw, Roll;
};

struct FPlane : public FVector {
    FLOAT W;
};

struct FBox {
    FVector Min;
    FVector Max;
    UBOOL IsValid;
};

struct FMatrix {
    FLOAT Determinant() const;
    FMatrix Inverse() const;

    FLOAT M[4][4];
};

class AProjector;
class ULevel;

class URenderDevice {
public:
    BYTE unk_0[0x58];
    UBOOL unk_58;                                           // guess: can draw projectors
};

class UEngine {
public:
    BYTE unk_0[0x38];
    URenderDevice *GRenDev;
};

class UClient {
public:
    BYTE unk_0[0x28];
    UEngine *Engine;
    BYTE unk_2c[0x54 - 0x2c];
    UBOOL Projectors;
};
extern UClient *GClient;

// The part of a projector the renderer keeps, shared by reference count.
class FProjectorRenderInfo {
public:
    FProjectorRenderInfo(AProjector *InProjector, FLOAT InExpires);     // RVA 0xc63c0

    FProjectorRenderInfo *AddReference()
    {
        ReferenceCount++;
        return this;
    }
    void Detach(ULevel *Level, UBOOL bDynamicAttach, UBOOL Force);       // RVA 0xc9830
    void RemoveReference()
    {
        if (--ReferenceCount == 0)
            delete this;
    }

    AProjector *Projector;
    INT ReferenceCount;
    INT LastRenderTime[2];                                  // a double, cleared in two halves
    DOUBLE Expires;
    void *Material;
    void *GradientTexture;
    BYTE MaterialBlendingOp;
    BYTE FrameBufferBlendingOp;
    FMatrix Matrix;
    FMatrix InvMatrix;
    FVector BoxCenter;
    FVector BoxExtent;
    FPlane FrustumPlanes[6];
    FMatrix WorldToTexture;
    DWORD ProjectorFlags;
};

// One projector on one primitive.
class FStaticProjectorInfo {
public:
    ~FStaticProjectorInfo();                                // RVA 0x8ffe0

    FProjectorRenderInfo *RenderInfo;
};

class UModel;
class FCollisionOctree;

// Only what projectors reach. The names of the projector lists are invented.
class ULevel {
public:
    BYTE unk_0[0x13c];
    UModel *Model;
    BYTE unk_140[0x190 - 0x140];
    DOUBLE unk_190;                                         // a clock; zero while the level loads
    BYTE unk_198[0x3a48 - 0x198];
    FCollisionOctree *Hash;
    BYTE unk_3a4c[0x4a98 - 0x3a4c];
    TArray<FProjectorRenderInfo *> DynamicAttachProjectors;
    TArray<FProjectorRenderInfo *> AttachedProjectors;
    TArray<FProjectorRenderInfo *> AbandonedProjectors;
    TArray<TArray<FStaticProjectorInfo *> *> PrimitiveProjectors;
    TArray<TArray<FProjectorRenderInfo *> *> ActorProjectors;
};

class ALevelInfo {
public:
    BYTE unk_0[0x1a4];
    ULevel *XLevel;
    BYTE unk_1a8[0x3b0 - 0x1a8];
    FLOAT TimeSeconds;
    BYTE unk_3b4[0x4a8 - 0x3b4];
    BYTE NetMode;
};

// The actor's virtual functions; only the ones used here are named.
class AActor {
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
    virtual void Attach();                                  // slot 78
    virtual void Detach(UBOOL Force);                       // slot 79
    virtual void VirtualSlot80();
    virtual void CalcMatrix();                              // slot 81

    void AttachProjector(AProjector *Projector);            // RVA 0x12a2a0

    BYTE unk_4[0x80 - 0x4];
    FVector Location;
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;
    BYTE unk_ec[0x100 - 0xec];
    void *StaticMesh;
    BYTE unk_104[0x1a0 - 0x104];
    ALevelInfo *Level;
    ULevel *XLevel;
    BYTE unk_1a8[0x1bc - 0x1a8];
    void *Mesh;
    BYTE unk_1c0[0x210 - 0x1c0];
    TArray<FProjectorRenderInfo *> Projectors;
    BYTE unk_21c[0x2bc - 0x21c];
    INT Tag;
    BYTE unk_2c0[0x2e8 - 0x2c0];
    DWORD unk_2e8_0 : 11;
    DWORD bStatic : 1;
    DWORD unk_2e8_12 : 13;
    DWORD bAcceptsProjectors : 1;
    DWORD unk_2e8_26 : 6;
    BYTE unk_2ec[0x2f8 - 0x2ec];
};

class AProjector : public AActor {
public:
    void AttachActor(AActor *Actor);
    void execForceAttachProjectorOnActor(struct FFrame &Stack, void *const Result);
    virtual void Attach();
    virtual void Detach(UBOOL Force);

    FPlane FrustumPlanes[6];
    BYTE unk_358[0x3b8 - 0x358];
    FMatrix WorldToTexture;
    FMatrix Matrix;
    BYTE unk_438[0x444 - 0x438];
    FBox Box;
    BYTE unk_460[0x464 - 0x460];
    FProjectorRenderInfo *RenderInfo;
    void *GradientTexture;
    void *ProjTexture;
    INT ProjectTag;
    BYTE MaterialBlendingOp;
    BYTE FrameBufferBlendingOp;
    DWORD bProjectBSP : 1;
    DWORD bProjectTerrain : 1;
    DWORD bProjectStaticMesh : 1;
    DWORD bProjectParticles : 1;
    DWORD bProjectActor : 1;
    DWORD bLevelStatic : 1;
    DWORD bClipBSP : 1;
    DWORD bClipStaticMesh : 1;
    DWORD bProjectOnUnlit : 1;
    DWORD bGradient : 1;
    DWORD bProjectOnBackfaces : 1;
    DWORD bProjectOnAlpha : 1;
    DWORD bProjectOnParallelBSP : 1;
    DWORD bDynamicAttach : 1;
    DWORD bBorderClampMode : 1;
};

#endif
