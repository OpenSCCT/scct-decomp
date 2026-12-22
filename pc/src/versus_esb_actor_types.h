// versus_esb_actor_types.h -- the soft body actors of the SoftBody package and the bodies they
// build
//
// Members of the actors carry the names of the script classes ESBPatchActor and ESBRopeActor.
// The other members are named after what the code does with them. Virtual functions without a
// recovered name are numbered by their slot.
#ifndef VERSUS_ESB_ACTOR_TYPES_H
#define VERSUS_ESB_ACTOR_TYPES_H

#include "versus_build.h"
#include "unreal_types.h"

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
class UObject;

extern FOutputDevice *GError;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);

class FVector {
public:
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector &Normalize(FLOAT Length);       // RVA 0x9e000
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &InNormal, FLOAT InW) : FVector(InNormal), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FPlane TransformFPlane(const FPlane &Plane) const;      // RVA 0x4fe60
    FPlane TransformNormal(const FVector &Normal) const
    {
        return TransformFPlane(FPlane(Normal, 0.f));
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

#endif
