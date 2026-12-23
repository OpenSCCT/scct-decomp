// esb_actor_types.h -- the soft body actors of the SoftBody package and the bodies they
// build
//
// Members of the actors carry the names of the script classes ESBPatchActor and ESBRopeActor.
// The other members are named after what the code does with them. Virtual functions without a
// recovered name are numbered by their slot.
#ifndef VERSUS_SOFTBODY_ESB_ACTOR_TYPES_H
#define VERSUS_SOFTBODY_ESB_ACTOR_TYPES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../math/core_math.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);

#define RAND_MAX 0x7fff
inline FLOAT appFrand()
{
    FLOAT Fraction = rand() * (1.0f / (RAND_MAX + 1));
    return Fraction;
}

class FArchive;
class FOutputDevice;
class UClass {
public:
    BYTE unk_0;
};

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);

enum { INDEX_NONE = -1 };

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
    FMatrix WorldToLocal() const;           // RVA 0x9e3b0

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
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();

    BYTE unk_28[0x50 - 0x28];
};

class UESoftBody : public UPrimitive {
public:
    UESoftBody(AActor *InOwner);            // RVA 0x9d860
    virtual ~UESoftBody();                  // RVA 0x9e8a0
    virtual void InitFromOwner();           // slot 33
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36(INT Unused);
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
    BYTE unk_70[0x100 - 0x70];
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
    DWORD unk_394;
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
    virtual void PostEditChange();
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

#endif
