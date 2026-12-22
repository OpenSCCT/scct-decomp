// versus_vertex_mesh_instance.h -- the animation interface of a vertex mesh instance
//
// The classes are named by their registrations. The virtual functions carry the names that the
// AActor script natives and the skeletal instance give the same slots.
#ifndef VERSUS_VERTEX_MESH_INSTANCE_H
#define VERSUS_VERTEX_MESH_INSTANCE_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_archive.h"
#include "versus_static_mesh_arrays.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
extern "C" __declspec(dllimport) double __cdecl floor(double);

template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template <class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }

struct FNameEntry {
    INT Index;
    DWORD Flags;
    FNameEntry *HashNext;
    TCHAR Name[64];
};
extern TArray<FNameEntry *> FName_Names;    // the global name table

enum EName { NAME_None };

class FName {
public:
    INT Index;

    FName() {}
    FName(EName N) : Index(N) {}
    const TCHAR *operator*() const { return FName_Names(Index)->Name; }
    UBOOL operator==(const FName &Other) const { return Index == Other.Index; }
    UBOOL operator!=(const FName &Other) const { return Index != Other.Index; }
};

template <class T> struct TList {
    T Element;
    TList *Next;
};

// The records of versus_animation_sequence.h, on this header's FName.
struct FMeshAnimNotify {
    FLOAT Time;
    FName Function;
    class UAnimNotify *NotifyObject;
};
struct FMeshAnimSeq {
    FName Name;
    TArray<FName> Groups;
    INT StartFrame;
    INT NumFrames;
    FLOAT Rate;
    TArray<FMeshAnimNotify> Notifys;
    INT unk_28;
};

class AActor;
class FLevelSceneNode;
class FDynamicActor;
class FDynamicLight;
class FRenderInterface;
class FMatrix;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FLOAT Size() const { return (FLOAT)sqrt(X * X + Y * Y + Z * Z); }
};

struct FBox {
    FBox() {}
    FBox(const FBox &Other)
        : Min(Other.Min.X, Other.Min.Y, Other.Min.Z), Max(Other.Max.X, Other.Max.Y, Other.Max.Z)
    {
    }
    FBox &operator+=(const FBox &Other);                    // 0x86830
    FBox operator+(const FBox &Other) const;                // 0x867c0
    FVector Min, Max;
};
struct FSphere {
    FVector Center;
    FLOAT Radius;
};
FArchive &operator<<(FArchive &Ar, FBox &Bound);            // 0x860d0
FArchive &operator<<(FArchive &Ar, FSphere &Sphere);        // 0x86060
template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);

class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const struct FGuid &, void **);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

class UObject : public FUnknown {
public:
    virtual ~UObject();
    virtual void ProcessEvent(class UFunction *, void *, void *);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);                   // slot 10, 0x15f50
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

    INT Index;
    BYTE unk_08[0x1c - 0x08];
    DWORD ObjectFlags;
    FName Name;
    class UClass *Class;
};

class UPrimitive : public UObject {
public:
    virtual void Serialize(FArchive &Ar)
    {
        UObject::Serialize(Ar);
        Ar << BoundingBox << BoundingSphere;
    }
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual FBox GetRenderBoundingBox(const AActor *Owner); // slot 24
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();

    FBox BoundingBox;                   // +0x28
    FSphere BoundingSphere;             // +0x40
};

class UMeshInstance;
class UMesh : public UPrimitive {
public:
    virtual void VirtualSlot30();
    UMeshInstance *MeshGetInstance(const AActor *Owner);    // 0xdf4e0
    UMeshInstance *DefaultInstance;     // +0x50
};

class ULodMesh : public UMesh {
public:
    BYTE unk_54[0x74 - 0x54];
    FVector Scale;                      // +0x74
    BYTE unk_80[0xd4 - 0x80];
    FLOAT LODStrength;                  // +0xd4
    BYTE unk_d8[0xf4 - 0xd8];
};

class UVertMesh : public ULodMesh {
public:
    BYTE unk_f4[0x118 - 0xf4];
    TArray<FMeshAnimSeq> AnimSeqs;      // +0x118
    TArray<FBox> BoundingBoxes;         // +0x124
};

class UAnimNotify : public UObject {
public:
    virtual void Notify(UMeshInstance *Instance, AActor *Owner); // slot 22
};

class UMeshInstance : public UPrimitive {
public:
    virtual AActor *GetActor();
    virtual void SetActor(AActor *InOwner);
    virtual UMesh *GetMesh();                               // slot 32
    virtual void SetMesh(UMesh *InMesh);
    virtual void SetStatus(INT Status);
    virtual INT GetStatus();
    virtual UBOOL UpdateAnimation(FLOAT DeltaSeconds);      // slot 36
    virtual UBOOL PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime,
                           UBOOL bLoop, UBOOL bBackwards, UBOOL bKeepFrame, INT Mirror);
    virtual void VirtualSlot38();
    virtual INT GetAnimCount();
    virtual void *GetAnimIndexed(INT Index);                // slot 40
    virtual void *GetAnimNamed(FName Name);
    virtual FName AnimGetName(void *Anim);
    virtual FName AnimGetGroup(void *Anim);
    virtual UBOOL AnimIsInGroup(void *Anim, FName Group);   // slot 44
    virtual FLOAT AnimGetFrameCount(void *Anim);
    virtual FLOAT AnimGetRate(void *Anim);
    virtual INT AnimGetNotifyCount(void *Anim);
    virtual FLOAT AnimGetNotifyTime(void *Anim, INT Index); // slot 48
    virtual const TCHAR *AnimGetNotifyText(void *Anim, INT Index);
    virtual UAnimNotify *AnimGetNotifyObject(void *Anim, INT Index);
    virtual UBOOL IsAnimating(INT Channel);
    virtual UBOOL StopAnimating();                          // slot 52
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual UBOOL IsAnimPastLastFrame(INT Channel);         // name invented from the test it makes
    virtual UBOOL AnimStopLooping(INT Channel);
    virtual FName GetActiveAnimSequence(INT Channel);
    virtual FLOAT GetActiveAnimRate(INT Channel);           // slot 60
    virtual FLOAT GetActiveAnimFrame(INT Channel);
    virtual void SetAnimFrame(INT Channel, FLOAT Frame, INT UnitFlag);
    virtual UBOOL SetAnimSequenceAt(FName Sequence, FLOAT Frame, INT unk_2, INT Channel); // slot 63, name invented
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void GetFrame(AActor *Owner, FLevelSceneNode *SceneNode, FVector *Vertices,
                          INT Stride, INT &VertexCount, INT Task); // slot 66
    virtual FMatrix MeshToWorld();
    virtual void Render(FDynamicActor *Actor, FLevelSceneNode *SceneNode,
                        TList<FDynamicLight *> *Lights, void *unk_3, FRenderInterface *RI);
    virtual void SetScale(FVector NewScale);                // slot 69
    virtual void MeshBuildBounds();
};

#pragma pack(push, 4)
class ULodMeshInstance : public UMeshInstance {
public:
    virtual void GetMeshVerts(AActor *Owner, FVector *Out, INT Stride, INT &Count);

    UMesh *Mesh;                        // +0x50
    AActor *Owner;                      // +0x54
    INT Status;
    unsigned __int64 LastFrame;
    BYTE unk_64[0x74 - 0x64];
    UBOOL unk_74;
};

class UVertMeshInstance : public ULodMeshInstance {
public:
    virtual void Serialize(FArchive &Ar);
    virtual FBox GetRenderBoundingBox(const AActor *Owner);
    virtual UBOOL UpdateAnimation(FLOAT DeltaSeconds);
    virtual INT GetAnimCount();
    virtual void *GetAnimIndexed(INT Index);
    virtual UBOOL AnimIsInGroup(void *Anim, FName Group);
    virtual FLOAT AnimGetNotifyTime(void *Anim, INT Index);
    virtual const TCHAR *AnimGetNotifyText(void *Anim, INT Index);
    virtual UAnimNotify *AnimGetNotifyObject(void *Anim, INT Index);
    virtual UBOOL IsAnimating(INT Channel);
    virtual UBOOL StopAnimating();
    virtual UBOOL IsAnimPastLastFrame(INT Channel);
    virtual UBOOL AnimStopLooping(INT Channel);
    virtual FName GetActiveAnimSequence(INT Channel);
    virtual FLOAT GetActiveAnimRate(INT Channel);
    virtual FLOAT GetActiveAnimFrame(INT Channel);
    virtual void SetAnimFrame(INT Channel, FLOAT Frame, INT UnitFlag);
    virtual UBOOL SetAnimSequenceAt(FName Sequence, FLOAT Frame, INT unk_2, INT Channel);
    virtual void SetScale(FVector NewScale);
    FMeshAnimSeq *FindAnimSeq(FName Name);                  // 0x81d00
    UVertMesh *GetVertMesh() { return (UVertMesh *)GetMesh(); }

    TArray<FVector> TweenVerts;         // +0x78
    TArray<FVector> CachedVerts;        // +0x84
    INT unk_90;
    FName unk_94;
    INT unk_98;
    UObject *unk_9c;
    INT unk_a0;
    INT unk_a4;
    BYTE unk_a8[0xb0 - 0xa8];
    FName AnimSequence;                 // +0xb0
    FLOAT AnimRate, AnimFrame, AnimLast, TweenRate;
    BYTE unk_c4[0xd4 - 0xc4];
    INT unk_d4;
    UBOOL bAnimLoop;                    // +0xd8
    UBOOL bNotifies;
};
#pragma pack(pop)

enum EDrawType { DT_None, DT_Sprite, DT_Mesh };

struct FAnimRep {
    FName AnimSequence;
    BYTE bAnimLoop, AnimRate, AnimFrame, TweenRate;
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
    virtual void AnimEnd(INT Channel);  // slot 48

    BYTE unk_28[0x8c - 0x28];
    FVector Velocity;                   // +0x8c
    BYTE unk_98[0x1bc - 0x98];
    UMesh *Mesh;                        // +0x1bc
    BYTE unk_1c0[0x1d4 - 0x1c0];
    UMeshInstance *MeshInstance;        // +0x1d4
    BYTE unk_1d8[0x2a8 - 0x1d8];
    FAnimRep SimAnim;                   // +0x2a8
    BYTE unk_2b0[0x2d9 - 0x2b0];
    BYTE DrawType;                      // +0x2d9
    BYTE unk_2da[0x2ec - 0x2da];
    DWORD unk_2ec_0 : 2;                // +0x2ec
    DWORD bNetDirty : 1;
    DWORD unk_2ec_3 : 7;
    DWORD bReplicateAnimations : 1;
    DWORD unk_2ec_11 : 21;

    UBOOL IsAnimating(INT Channel)
    {
        if (DrawType == DT_Mesh && Mesh) {
            Mesh->MeshGetInstance(this);
            return MeshInstance->IsAnimating(Channel);
        }
        return 0;
    }
    void ReplicateAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT Frame, FLOAT TweenRate,
                       FLOAT Last, UBOOL bLooping);         // 0x8ecc0
};

typedef char UObject_size[sizeof(UObject) == 0x28 ? 1 : -1];
typedef char UVertMesh_boxes[sizeof(UVertMesh) == 0x130 ? 1 : -1];
typedef char UVertMeshInstance_size[sizeof(UVertMeshInstance) == 0xe0 ? 1 : -1];

#endif
