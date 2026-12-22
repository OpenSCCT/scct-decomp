// versus_esb_classes.h -- the soft bodies of the SoftBody package, their render data and their actors
//
// The class names and sizes come from the class registrations. Members of the actors carry the
// names of the script classes ESBPatchActor, ESBRopeActor and ESBChainActor. The other members are
// named after what the code does with them. Virtual functions without a recovered name are
// numbered by their slot.
#ifndef VERSUS_ESB_CLASSES_H
#define VERSUS_ESB_CLASSES_H

#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned __int64 QWORD;
typedef unsigned short _WORD;

extern "C" __declspec(dllimport) int __cdecl rand(void);

#define RAND_MAX 0x7fff
inline FLOAT appFrand()
{
    FLOAT Fraction = rand() * (1.0f / (RAND_MAX + 1));
    return Fraction;
}

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);

    INT ArVer;                              // +0x04
    INT ArNetVer;
    INT ArLicenseeVer;
    UBOOL ArIsLoading;                      // +0x10
    UBOOL ArIsSaving;                       // +0x14

    UBOOL IsLoading() { return ArIsLoading; }
    UBOOL IsSaving() { return ArIsSaving; }
    FArchive &ByteOrderSerialize(void *V, INT Length)
    {
        Serialize(V, Length);
        return *this;
    }
};
inline FArchive &operator<<(FArchive &Ar, INT &I) { return Ar.ByteOrderSerialize(&I, sizeof(I)); }

class FOutputDevice;
class UClass {
public:
    BYTE unk_0;
};
class UObject;

extern FOutputDevice *GError;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

class FArray {
public:
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray();
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

template<class T> struct TList;
struct FDynamicActor;
struct FDynamicLightList;
class FLevelSceneNode;
class FProjectorRenderInfo;
class FRenderInterface;
class FRainVertexStream;
class FRawIndexBuffer;

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);

class FVector {
public:
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector &Normalize(FLOAT Length);       // RVA 0x9e000, scales the vector to that length
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FPlane TransformFPlane(const FPlane &P) const throw();
    FPlane TransformNormal(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 0.0f));
    }
};

extern const FVector &GMath_Zero;
extern const FVector &GMath_UnitX;

// A box between two corners. An empty box has the unit vector X for its lower corner and zero for
// its upper one, which no real box can have. The link names it after its first known function.
class UnnamedBox_4f800 {
public:
    UnnamedBox_4f800() : Min(GMath_UnitX), Max(GMath_Zero) {}
    UnnamedBox_4f800 &operator+=(const FVector &Other);     // RVA 0x4f820

    FVector Min;
    FVector Max;
};
typedef UnnamedBox_4f800 FBox;

class FName {
public:
    INT Index;

    FName(INT InIndex) : Index(InIndex) {}
};
enum { NAME_None = 0 };
enum { INDEX_NONE = -1 };
enum EObjectFlags { RF_Destroyed = 0x00800000, RF_DebugDestroy = 0x80000000 };

class UObject {
public:
    UObject() {}
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual ~UObject();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();       // after a property was edited
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                         DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);
    UBOOL ConditionalDestroy()
    {
        if (Index != INDEX_NONE && !(ObjectFlags & RF_Destroyed)) {
            ObjectFlags = (ObjectFlags & ~(RF_DebugDestroy | RF_Destroyed)) | RF_Destroyed;
            Destroy();
            return 1;
        }
        return 0;
    }

    INT Index;
    BYTE unk_8[0x1c - 0x8];
    DWORD ObjectFlags;                      // +0x1c
    BYTE unk_20[0x28 - 0x20];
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
    FMatrix &LocalToWorld(FMatrix &Result) const;       // RVA 0x9e5b0
    FMatrix WorldToLocal() const;                       // RVA 0x9e3b0

    BYTE unk_28[0x1a4 - 0x28];
    UObject *XLevel;                        // +0x1a4
    BYTE unk_1a8[0x2f8 - 0x1a8];
};

class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();

    BYTE unk_28[0x50 - 0x28];
};

struct FESBParticle {                       // 0x48 bytes
    DWORD bFixed : 1;                       // +0x00
    FVector Location;                       // +0x04
    BYTE unk_10[0x48 - 0x10];
};

// The vertex of a soft body. Its serializer is recorded at 0x1fd420.
struct FStreamVertex {                      // 0x20 bytes
    FVector Position;
    FVector Normal;
    FLOAT U;
    FLOAT V;
};
FArchive &operator<<(FArchive &Ar, TArray<FStreamVertex> &A);
FArchive &operator<<(FArchive &Ar, TArray<_WORD> &A);

class UESoftBody : public UPrimitive {
public:
    UESoftBody();                           // RVA 0x999d0
    UESoftBody(AActor *InOwner);            // RVA 0x9d860
    virtual ~UESoftBody();                  // RVA 0x9e8a0
    virtual void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                        FDynamicLightList *Lights, TList<FProjectorRenderInfo *> *Projectors,
                        FRenderInterface *RI);              // slot 30
    virtual void BuildRenderData();         // slot 31
    virtual void RenderStreams(FRainVertexStream *VertexStream, FRawIndexBuffer *IndexBuffer,
                               FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                               FDynamicLightList *Lights,
                               TList<FProjectorRenderInfo *> *Projectors,
                               FRenderInterface *RI);       // slot 32, invented name
    virtual void InitFromOwner();           // slot 33
    virtual void SerializeStreams(FArchive &Ar);            // slot 34, invented name
    virtual void VirtualSlot35();
    virtual void Update(FLOAT NewDeltaTime);                // slot 36, invented name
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
    virtual void AddImpulse(INT Particle, const FVector &Impulse);  // slot 48
    virtual void VirtualSlot49();
    virtual void BulletHit(const FVector &Momentum);                // slot 50, invented name
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void ExecCommand(const TCHAR *Cmd, FOutputDevice *Ar);  // slot 53
    virtual void AddParticle(UBOOL bFixed, const FVector &Location, FLOAT U, FLOAT V);
    virtual void AddLink(INT ParticleA, INT ParticleB, FLOAT Length);

    INT Version;                            // +0x50
    AActor *Owner;                          // +0x54
    FBox Bounds;                            // +0x58
    TArray<FESBParticle> Particles;         // +0x70
    BYTE unk_7c[0x100 - 0x7c];
    INT NumIterations;                      // +0x100
    INT NumNormalizeIterations;             // +0x104
    INT SizeU;                              // +0x108
    INT SizeV;                              // +0x10c
    BYTE unk_110[0x134 - 0x110];
    FLOAT HitDamping;                       // +0x134
    BYTE unk_138[0x15c - 0x138];

    void SetSize(INT InSizeU, INT InSizeV)
    {
        SizeU = InSizeU;
        SizeV = InSizeV;
    }
};

class AESoftBodyActor : public AActor {
public:
    virtual void Build(const TCHAR *Cmd);   // slot 78, invented name
    virtual void VirtualSlot79();

    UESoftBody *SoftBody;                   // +0x2f8
    BYTE unk_2fc[0x380 - 0x2fc];
    INT BulletHitFactor;                    // +0x380
    BYTE unk_384[0x394 - 0x384];
};

class AESBPatchActor : public AESoftBodyActor {
public:
    virtual void VirtualSlot16();
    virtual void Build(const TCHAR *Cmd);

    BITFIELD FixedTopLeft : 1;
    BITFIELD FixedTopRight : 1;
    BITFIELD FixedBottomLeft : 1;
    BITFIELD FixedBottomRight : 1;
    BITFIELD FixedTop : 1;
    BITFIELD FixedBottom : 1;
    BITFIELD FixedLeft : 1;
    BITFIELD FixedRight : 1;
    BITFIELD prevTopLeftFixed : 1;
    BITFIELD prevTopRightFixed : 1;
    BITFIELD prevBottomLeftFixed : 1;
    BITFIELD prevBottomRightFixed : 1;
    BITFIELD prevTopFixed : 1;
    BITFIELD prevBottomFixed : 1;
    BITFIELD prevLeftFixed : 1;
    BITFIELD prevRightFixed : 1;
    FLOAT scaleU;                           // +0x398
    FLOAT scaleV;                           // +0x39c
    FLOAT ULength;                          // +0x3a0
    FLOAT VLength;                          // +0x3a4
    FLOAT prevUlength;                      // +0x3a8
    FLOAT prevVlength;                      // +0x3ac
    INT nbU;                                // +0x3b0
    INT nbV;                                // +0x3b4
    INT prevNbU;                            // +0x3b8
    INT prevNbV;                            // +0x3bc
};

class AESBStripDoorActor : public AESBPatchActor {
public:
    virtual void Build(const TCHAR *Cmd);
};

class AESBRopeActor : public AESoftBodyActor {
public:
    virtual void VirtualSlot16();
    virtual void Build(const TCHAR *Cmd);

    FLOAT scaleU;                           // +0x394
    FLOAT lengthV;                          // +0x398
    INT nbSeg;                              // +0x39c
    FLOAT Length;                           // +0x3a0
    FLOAT Radius;                           // +0x3a4
    INT prevNbSeg;                          // +0x3a8
    FLOAT prevLength;                       // +0x3ac
    FLOAT nbU;                              // +0x3b0
    FLOAT nbV;                              // +0x3b4
};

class AESBChainActor : public AESBRopeActor {
public:
    virtual void Build(const TCHAR *Cmd);
};

// One component of a vertex: its type and its use.
struct FVertexComponent {
    INT Type;
    INT Function;
};

class FRenderResource {
public:
    virtual void VirtualSlot0();
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
};

class FVertexStream : public FRenderResource {
public:
    virtual INT GetStride();
    virtual INT GetSize();
    virtual void VirtualSlot5();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

#pragma pack(push, 4)
// The vertices a soft body streams. versus_rain_volume_link.cpp has the body of the constructor,
// under this name.
class FRainVertexStream : public FVertexStream {
public:
    FRainVertexStream();                    // RVA 0x1fd4e0
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);

    TArray<FStreamVertex> Vertices;         // +0x04
    QWORD CacheId;                          // +0x10
    INT Revision;                           // +0x18
};
inline FArchive &operator<<(FArchive &Ar, FRainVertexStream &Stream)
{
    return Ar << Stream.Vertices << Stream.Revision;
}

class FRawIndexBuffer : public FRenderResource {
public:
    FRawIndexBuffer();                      // RVA 0x1126e0

    TArray<_WORD> Indices;                  // +0x04
    QWORD CacheId;                          // +0x10
    INT Revision;                           // +0x18
};
inline FArchive &operator<<(FArchive &Ar, FRawIndexBuffer &Buffer)
{
    return Ar << Buffer.Indices << Buffer.Revision;
}
#pragma pack(pop)

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Memory) { return (void *)Memory; }

#define DECLARE_ESB_CLASS(Class) \
    void *operator new(unsigned int, UObject *InOuter, FName InName = NAME_None, DWORD Flags = 0) \
    { \
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags, 0, GError, 0, 0); \
    } \
    void *operator new(unsigned int, EInternal *Memory) { return (void *)Memory; } \
    static void InternalConstructor(void *X); \
    static UClass PrivateStaticClass

// SoftBody.ESBRope: 0x19c bytes
class UESBRope : public UESoftBody {
public:
    DECLARE_ESB_CLASS(UESBRope);
    UESBRope() {}
    UESBRope(AActor *InOwner);
    virtual ~UESBRope();
    virtual void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                        FDynamicLightList *Lights, TList<FProjectorRenderInfo *> *Projectors,
                        FRenderInterface *RI);
    virtual void BuildRenderData();
    virtual void SerializeStreams(FArchive &Ar);
    virtual void Update(FLOAT NewDeltaTime);
    virtual void BulletHit(const FVector &Momentum);

    INT HitParticles[2];                    // +0x15c, INDEX_NONE for none
    FRainVertexStream VertexStream;         // +0x164
    FRawIndexBuffer IndexBuffer;            // +0x180
};

// SoftBody.ESBChain: 0x19c bytes
class UESBChain : public UESBRope {
public:
    DECLARE_ESB_CLASS(UESBChain);
    UESBChain() {}
    UESBChain(AActor *InOwner);
    virtual ~UESBChain();
};

// SoftBody.ESBPatch: 0x1a4 bytes
class UESBPatch : public UESoftBody {
public:
    DECLARE_ESB_CLASS(UESBPatch);
    UESBPatch() {}
    UESBPatch(AActor *InOwner);
    virtual ~UESBPatch();
    virtual void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                        FDynamicLightList *Lights, TList<FProjectorRenderInfo *> *Projectors,
                        FRenderInterface *RI);
    virtual void BuildRenderData();
    virtual void SerializeStreams(FArchive &Ar);

    INT HitParticles[4];                    // +0x15c, INDEX_NONE for none
    FRainVertexStream VertexStream;         // +0x16c
    FRawIndexBuffer IndexBuffer;            // +0x188
};

// SoftBody.ESBStripDoor: 0x1a4 bytes
class UESBStripDoor : public UESBPatch {
public:
    DECLARE_ESB_CLASS(UESBStripDoor);
    UESBStripDoor() {}
    virtual ~UESBStripDoor();
};

#endif
