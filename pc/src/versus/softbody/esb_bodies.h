// esb_bodies.h -- the soft bodies of the SoftBody package with their render data
//
// The class names and sizes come from the class registrations. The members are named after what
// the code does with them.
#ifndef VERSUS_SOFTBODY_ESB_BODIES_H
#define VERSUS_SOFTBODY_ESB_BODIES_H

#include "esb_actor_types.h"

// The vertices a soft body streams. particles/rain_volume_link.cpp has the body of the constructor,
// under this name.
class FRainVertexStream {
public:
    FRainVertexStream();                    // RVA 0x1fd4e0
    virtual ~FRainVertexStream();

    BYTE unk_4[0x18];
};

class FRawIndexBuffer {
public:
    FRawIndexBuffer();                      // RVA 0x1126e0
    virtual ~FRawIndexBuffer();

    BYTE unk_4[0x18];
};

// SoftBody.ESBRope: 0x19c bytes
class UESBRope : public UESoftBody {
public:
    UESBRope(AActor *InOwner);
    virtual ~UESBRope();
    void *operator new(unsigned int, UObject *InOuter, FName InName = NAME_None, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags, 0, GError, 0, 0);
    }
    static UClass PrivateStaticClass;

    INT unk_15c;
    INT unk_160;
    FRainVertexStream VertexStream;         // +0x164
    FRawIndexBuffer IndexBuffer;            // +0x180
};

// SoftBody.ESBPatch: 0x1a4 bytes
class UESBPatch : public UESoftBody {
public:
    UESBPatch(AActor *InOwner);
    virtual ~UESBPatch();
    virtual void BulletHit(const FVector &Momentum);
    void *operator new(unsigned int, UObject *InOuter, FName InName = NAME_None, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags, 0, GError, 0, 0);
    }
    static UClass PrivateStaticClass;

    INT HitParticles[4];                    // +0x15c, INDEX_NONE for none
    FRainVertexStream VertexStream;         // +0x16c
    FRawIndexBuffer IndexBuffer;            // +0x188
};

// SoftBody.ESBStripDoor: 0x1a4 bytes
class UESBStripDoor : public UESBPatch {
public:
    UESBStripDoor(AActor *InOwner);
    virtual ~UESBStripDoor();
    void *operator new(unsigned int, UObject *InOuter, FName InName = NAME_None, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags, 0, GError, 0, 0);
    }
    static UClass PrivateStaticClass;
};

#endif
