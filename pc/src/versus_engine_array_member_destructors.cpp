// versus_engine_array_member_destructors.cpp -- destructors of Engine classes that own arrays
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. Names, element types and offsets of script members come from the script packages; a
// range named unk_<offset> holds members the destructors do not touch.
#include "versus_archive.h"
#include "versus_member_array_types.h"
#include "versus_memory_operators.h"

// The array and string members of a script class. The class object gives them their values, so the
// C++ types have no constructor work of their own; the destructor is the parent's.
template<class T> class TArrayNoInit : public TArray<T> {
public:
    TArrayNoInit() {}
};

class FStringNoInit : public FString {
public:
    FStringNoInit() {}
};

// An array without a capacity field; its allocation tag is "FSArray".
class FSArray {
public:
    void *Data;
    INT ArrayNum;
    ~FSArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);     // RVA 0x11aa0
};

template<class T> class TSArray : public FSArray {
public:
    ~TSArray() { Remove(0, ArrayNum, sizeof(T)); }
};

template<class T> class TSArrayNoInit : public TSArray<T> {
public:
    TSArrayNoInit() {}
};

// The part of a lazy array that remembers where its data is in the package file.
class FLazyLoader {
public:
    virtual void Load() = 0;
    virtual void Unload() = 0;
    FArchive *SavedAr;
    INT SavedPos;
};

template<class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    virtual void Load();
    virtual void Unload();
    ~TLazyArray();                                          // RVA 0xa8df0
};

// The sound data. The class is named by the sibling symbol lists.
class FSoundData : public TLazyArray<BYTE> {
public:
    class USound *Owner;
};

// Engine.Sound
class USound : public UObject {
public:
    virtual ~USound();

    FSoundData       RawData;
    BYTE             unk_44[0x48 - 0x44];
    FString          unk_48;
    BYTE             unk_54[0x6c - 0x54];
    TArray<USound *> SubSounds;
    TArray<INT>      unk_78;            // four-byte elements; an integer array is a guess
};

// Engine.InteractionMaster
class UInteractions : public UObject {
public:
    virtual ~UInteractions();                               // RVA 0xa2c60
    BYTE unk_28[0x34 - 0x28];
};

class UInteractionMaster : public UInteractions {
public:
    virtual ~UInteractionMaster();

    TArrayNoInit<class UInteraction *> GlobalInteractions;
    BYTE unk_40[0x44 - 0x40];
};

// Engine.EMFChannelTextures
class UMaterial : public UObject {
public:
    virtual ~UMaterial();                                   // RVA 0x99450
    BYTE unk_28[0x4c - 0x28];
};

class UEMFChannelTextures : public UMaterial {
public:
    virtual ~UEMFChannelTextures();

    TArrayNoInit<UMaterial *> EMFTextures;
};

// Engine.SkinVertexBuffer. The element type is not identified.
struct FElement_40 { BYTE unk_0[0x40]; };

class URenderResource : public UObject {
public:
    virtual ~URenderResource();                             // RVA 0xa6b50
    BYTE unk_28[0x2c - 0x28];
};

class USkinVertexBuffer : public URenderResource {
public:
    virtual ~USkinVertexBuffer();

    TArray<FElement_40> unk_2c;
};

// The simulated body of a soft body actor. Two of its arrays are named; the names are invented
// after their use.
struct FESBParticle { BYTE unk_0[0x48]; };
struct FESBConstraint { BYTE unk_0[0xc]; };
struct FElement_1c { BYTE unk_0[0x1c]; };

class UESoftBody : public UPrimitive {
public:
    virtual ~UESoftBody();

    BYTE                   unk_54[0x70 - 0x54];
    TArray<FESBParticle>   Particles;
    TArray<FESBConstraint> Constraints;
    TArray<FElement_10>    unk_88;
    TArray<FElement_10>    unk_94;
    TArray<FElement_18>    unk_a0;
    TArray<FElement_10>    unk_ac;
    BYTE                   unk_b8[0x11c - 0xb8];
    TArray<FElement_1c>    unk_11c;
};

// The render data of a rain volume: a vertex stream and an index buffer. Only the arrays need
// destruction.
class FRenderResource {
public:
    virtual void VirtualSlot0();
};

class FRainVertexStream : public FRenderResource {
public:
    TArray<FElement_18> Vertices;
    BYTE                unk_10[0xc];
};

class FRawIndexBuffer : public FRenderResource {
public:
    TArray<_WORD> Indices;
    BYTE          unk_10[0xc];
};

class UERainPrimitive : public UPrimitive {
public:
    virtual ~UERainPrimitive();

    FRainVertexStream VertexStream;
    FRawIndexBuffer   IndexBuffer;
};

// Engine.ParticleEmitter
struct FRange { FLOAT Min, Max; };

struct FParticleColorScale {
    FLOAT RelativeTime;
    DWORD Color;
};

struct FParticleRevolutionScale {
    FLOAT   RelativeTime;
    FVector RelativeRevolution;
};

struct FParticleTimeScale {
    FLOAT RelativeTime;
    FLOAT RelativeSize;
};

struct FParticleSound {
    USound *Sound;
    FRange  Radius;
    FRange  Pitch;
    INT     Weight;
    FRange  Volume;
    FRange  Probability;
};

struct FParticleVelocityScale {
    FLOAT   RelativeTime;
    FVector RelativeVelocity;
};

struct FParticle { BYTE unk_0[0xc4]; };

class UParticleEmitter : public UObject {
public:
    virtual ~UParticleEmitter();

    BYTE                                   unk_28[0x120 - 0x28];
    TArrayNoInit<FParticleColorScale>      ColorScale;
    BYTE                                   unk_12c[0x15c - 0x12c];
    FStringNoInit                          Name;
    BYTE                                   unk_168[0x224 - 0x168];
    TArrayNoInit<FParticleRevolutionScale> RevolutionScale;
    BYTE                                   unk_230[0x288 - 0x230];
    TSArrayNoInit<FParticleTimeScale>      SizeScale;
    BYTE                                   unk_290[0x2ac - 0x290];
    TArrayNoInit<FParticleSound>           Sounds;
    BYTE                                   unk_2b8[0x2ec - 0x2b8];
    TArrayNoInit<FLOAT>                    SubdivisionScale;
    BYTE                                   unk_2f8[0x384 - 0x2f8];
    TArrayNoInit<FParticleVelocityScale>   VelocityScale;
    BYTE                                   unk_390[0x3a4 - 0x390];
    TSArrayNoInit<FParticle>               Particles;
};

// Engine.Actor
struct FBatchReference { BYTE unk_0[0x8]; };
struct FProjectorRenderInfoPtr { void *Ptr; };
struct FStaticMeshProjectorRenderInfoPtr { void *Ptr; };

class AActor : public UObject {
public:
    virtual ~AActor();

    BYTE                                                unk_28[0x138 - 0x28];
    TArrayNoInit<FBatchReference>                       StaticSectionBatches;
    BYTE                                                unk_144[0x1c4 - 0x144];
    TArrayNoInit<INT>                                   Leaves;
    BYTE                                                unk_1d0[0x1dc - 0x1d0];
    TArrayNoInit<AActor *>                              Touching;
    TArrayNoInit<INT>                                   OctreeNodes;
    BYTE                                                unk_1f4[0x204 - 0x1f4];
    TArrayNoInit<AActor *>                              Attached;
    TArrayNoInit<FProjectorRenderInfoPtr>               Projectors;
    TArrayNoInit<FStaticMeshProjectorRenderInfoPtr>     StaticMeshProjectors;
    BYTE                                                unk_228[0x240 - 0x228];
    TArrayNoInit<UMaterial *>                           Skins;
    BYTE                                                unk_24c[0x25c - 0x24c];
    TArrayNoInit<AActor *>                              IgnoredEchelonLights;
    BYTE                                                unk_268[0x2f8 - 0x268];
};

// USound::~USound
USound::~USound()
{
    ConditionalDestroy();
}

// UInteractionMaster::~UInteractionMaster
UInteractionMaster::~UInteractionMaster()
{
    ConditionalDestroy();
}

// UEMFChannelTextures::~UEMFChannelTextures
UEMFChannelTextures::~UEMFChannelTextures()
{
    ConditionalDestroy();
}

// USkinVertexBuffer::~USkinVertexBuffer
USkinVertexBuffer::~USkinVertexBuffer()
{
    ConditionalDestroy();
}

// UESoftBody::~UESoftBody
UESoftBody::~UESoftBody()
{
    ConditionalDestroy();
}

// UERainPrimitive::~UERainPrimitive
UERainPrimitive::~UERainPrimitive()
{
    ConditionalDestroy();
}

// UParticleEmitter::~UParticleEmitter
UParticleEmitter::~UParticleEmitter()
{
    ConditionalDestroy();
}

// AActor::~AActor
AActor::~AActor()
{
    ConditionalDestroy();
}
