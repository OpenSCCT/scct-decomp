// engine_array_member_destructors.cpp -- destructors of Engine classes that own arrays
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class are
// destroyed. Names, element types and offsets of script members come from the script packages; a
// range named unk_<offset> holds members the destructors do not touch.
#include "../core/archive_bytes.h"
#include "../core/member_array_types.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
#include "../core/containers.h"
#include "../core/string_no_init.h"
#include "../softbody/soft_body_records.h"
#include "../particles/particle_records.h"
#include "../core/lazy_array.h"
#include "../actor/actor_types.h"
#include "../engine/interactions.h"
#include "../sound/sound.h"
#include "../materials/material.h"
#include "../render/raw_streams.h"
#include "../actor/actor_script_pointers.h"
#include "../actor/actor.h"
#include "../core/simple_array.h"

template<class T> class TSArrayNoInit : public TSArray<T> {
public:
    TSArrayNoInit() {}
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
struct FESBConstraint { BYTE unk_0[0xc]; };
struct FElement_1c { BYTE unk_0[0x1c]; };

class UESoftBody : public UPrimitive {
public:
    virtual ~UESoftBody();

    BYTE                   unk_50[0x70 - 0x50];
    TArray<FESBParticle>   Particles;
    TArray<FESBConstraint> Constraints;
    TArray<FElement_10>    unk_88;
    TArray<FElement_10>    unk_94;
    TArray<FElement_18>    unk_a0;
    TArray<FElement_10>    unk_ac;
    BYTE                   unk_b8[0x11c - 0xb8];
    TArray<FElement_1c>    unk_11c;
};

#pragma pack(push, 4)
class FRainVertexStream : public FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
    TArray<FElement_18> Vertices;
    QWORD               CacheId;
    INT                 Revision;
};
#pragma pack(pop)

class UERainPrimitive : public UPrimitive {
public:
    virtual ~UERainPrimitive();

    class AERainVolume *Volume;
    FRainVertexStream VertexStream;
    FRawIndexBuffer   IndexBuffer;
};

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
