// versus_controller_hearing.h -- what AController::CanHearSound reads (Versus)
//
// Member names and offsets come from the script class index; ULevel's and UModel's from the code
// that uses them.
#ifndef VERSUS_CONTROLLER_HEARING_H
#define VERSUS_CONTROLLER_HEARING_H

typedef unsigned char BYTE;
typedef short SWORD;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef double DOUBLE;

enum { INDEX_NONE = -1 };

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
};

struct FPlane : public FVector {
    FLOAT W;

    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
};

inline FLOAT Square(FLOAT Value) { return Value * Value; }

template <class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
    const T &operator()(INT i) const { return Data[i]; }
};

class UClass;
class AActor;
class AZoneInfo;
class ALevelInfo;
struct FCheckResult;

class UObject {
public:
    void *VTable;
    BYTE unk_4[0x24 - 0x4];
    UClass *Class;                          // +0x24

    UBOOL IsA(const UClass *SomeBase) const;
};

class UStruct : public UObject {
public:
    UStruct *SuperField;                    // +0x28

    UStruct *GetSuperStruct() const { return SuperField; }
};

class UClass : public UStruct {
};

// Object, if it is of class T or of a class made from it.
template <class T> inline T *Cast(UObject *Object)
{
    if (Object)
        for (UStruct *C = Object->Class; C; C = C->GetSuperStruct())
            if (C == &T::PrivateStaticClass)
                return (T *)Object;
    return 0;
}

struct FPointRegion {
    AZoneInfo *Zone;
    INT iLeaf;
    BYTE ZoneNumber;

    FPointRegion() {}
    FPointRegion(AZoneInfo *InLevel) : Zone(InLevel), iLeaf(INDEX_NONE), ZoneNumber(0) {}
};

struct FZoneProperties {
    AZoneInfo *ZoneActor;
    BYTE unk_4[0x10 - 0x4];
};

struct FBspNode {
    FPlane Plane;
    BYTE unk_10[0x30 - 0x10];
    INT iChild[2];                          // +0x30, back and front
    BYTE unk_38[0x4c - 0x38];
    SWORD iLeaf[2];                         // +0x4c
    BYTE unk_50[0x58 - 0x50];
    BYTE iZone[2];                          // +0x58
    BYTE NumVertices;
    BYTE NodeFlags;

    UBOOL IsCsg() const { return NumVertices > 0 && !(NodeFlags & 0x21); }
};

class UModel : public UObject {
public:
    BYTE unk_28[0x54 - 0x28];
    TArray<FBspNode> Nodes;                 // +0x54
    BYTE unk_60[0x104 - 0x60];
    UBOOL RootOutside;                      // +0x104
    BYTE unk_108[0x114 - 0x108];
    TArray<FZoneProperties> Zones;          // +0x114

    AZoneInfo *GetZoneActor(INT i) const { return i < Zones.Num() ? Zones(i).ZoneActor : 0; }
    BYTE FastLineCheck(const FVector &End, const FVector &Start);
    FPointRegion PointRegion(AZoneInfo *Zone, const FVector &Location) const;
};

class ULevel : public UObject {
public:
    BYTE unk_28[0x13c - 0x28];
    UModel *Model;                          // +0x13c
    BYTE unk_140[0x3a68 - 0x140];
    BYTE ZoneDist[64][64];                  // +0x3a68, zones a sound crosses between two zones

    // The part of a sound's radius left between two zones (0xf82a0, name invented).
    FLOAT ZoneAttenuation(INT ZoneA, INT ZoneB, FLOAT PerZone)
    {
        INT Dist = ZoneDist[ZoneA][ZoneB];
        return (FLOAT)pow(PerZone, (DOUBLE)(Dist * Dist));
    }

    UBOOL CheckSoundOcclusion(INT Occlusion, const FVector &End, const FVector &Start,
                              AActor *SoundMaker);      // 0xf8240, name invented
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags, const FVector &Extent);
};

class AActor : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FVector Location;                       // +0x80
    BYTE unk_8c[0x1a0 - 0x8c];
    ALevelInfo *Level;                      // +0x1a0
    ULevel *XLevel;                         // +0x1a4
    BYTE unk_1a8[0x2e5 - 0x1a8];
    BYTE SoundOcclusion;                    // +0x2e5
    BYTE unk_2e6[0x2f8 - 0x2e6];

    ULevel *GetLevel() const { return XLevel; }
};

class AMover : public AActor {
public:
    static UClass PrivateStaticClass;

    BYTE unk_2f8[0x31c - 0x2f8];
    FVector KeyPos[8];                      // +0x31c
    FVector BasePos;                        // +0x37c
    BYTE unk_388[0x4df - 0x388];
    BYTE KeyNum;                            // +0x4df
};

class AController : public AActor {
public:
    UBOOL CanHearSound(const FVector &HearSource, AActor *SoundMaker, FLOAT Radius);
};

#endif
