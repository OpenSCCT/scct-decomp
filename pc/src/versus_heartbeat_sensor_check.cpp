// versus_heartbeat_sensor_check.cpp -- ASGadHeartBeatSensor::execCheckForPawn (Versus)
//
// The script native SBase.SGadHeartBeatSensor.CheckForPawn, as the SBase native registration
// table names it. The member names are not recovered: every member is named by its offset.

#include "versus_build.h"

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef unsigned long DWORD;
typedef unsigned long BITFIELD;
typedef int INT;
typedef float FLOAT;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline FLOAT appSqrt(FLOAT A) { return (FLOAT)sqrt(A); }

template <class T> inline T Square(const T A) { return A * A; }

enum EName {
    NAME_None = 0
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    __declspec(noinline) FVector SafeNormalInPlace();
};

__declspec(dllimport) extern const FVector GZeroVector;

struct FRotator {
    INT Pitch, Yaw, Roll;

    FVector Vector();
};

template <class T> struct TArray {
    T  *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    T &operator()(INT i) { return Data[i]; }
};

class UObject;
class UStruct;

class __declspec(novtable) FOutputDevice {
public:
    virtual void Serialize(const TCHAR *V, EName Event) = 0;
};

struct FFrame : public FOutputDevice {
    UStruct *Node;
    UObject *Object;
    BYTE    *Code;
    BYTE    *Locals;
};

class ASGadHeartBeatSensor;

// The object whose rotation gives the sensor's facing; its class is not identified.
struct UnkType_10abd0e0_View {
    BYTE     unk_0[0xe0];
    FRotator unk_e0;
};

// The sensor's holder and the actors it scans share this layout; the class is not identified.
struct UnkType_10abd0e0_Actor {
    BYTE                   unk_0[0x80];
    FVector                unk_80;
    BYTE                   unk_8c[0x38c - 0x8c];
    UnkType_10abd0e0_View *unk_38c;
    BYTE                   unk_390[0xa90 - 0x390];
    ASGadHeartBeatSensor  *unk_a90;
    BYTE                   unk_a94[0xab4 - 0xa94];
    BYTE                   unk_ab4;
    BYTE                   unk_ab5[0xaf4 - 0xab5];
    BITFIELD               unk_af4_0 : 1;
    BITFIELD               unk_af4_1 : 1;
};

struct UnkType_10abd0e0_List {
    BYTE                             unk_0[0x5c];
    TArray<UnkType_10abd0e0_Actor *> unk_5c;
};

class ASGadHeartBeatSensor {
public:
    BYTE                    unk_0[0x104];
    UnkType_10abd0e0_Actor *unk_104;
    BYTE                    unk_108[0x1a4 - 0x108];
    UnkType_10abd0e0_List  *unk_1a4;
    BYTE                    unk_1a8[0x35c - 0x1a8];
    FLOAT                   fDetectionDistance;
    FLOAT                   fDemiAngle;
    BYTE                    fDateActivation[0x368 - 0x364];
    INT                     StateOfDetect;

    void execCheckForPawn(FFrame &Stack, void *const Result);
};

// Retail 0x140e00 (unit versus-vd-140e00), reproduced so the link gives it the retail register
// convention (ecx = this, edx = result). The method name is the neutral one that unit uses.
FVector FVector::SafeNormalInPlace()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f)
    {
        FLOAT Scale = 1.0f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    return GZeroVector;
}

// ASGadHeartBeatSensor::execCheckForPawn
void ASGadHeartBeatSensor::execCheckForPawn(FFrame &Stack, void *const Result)
{
    Stack.Code++;

    if (unk_104 && unk_104->unk_a90 == this && unk_104->unk_ab4) {
        StateOfDetect = 0;
        for (INT i = 0; i < unk_1a4->unk_5c.Num(); i++) {
            UnkType_10abd0e0_Actor *Other = unk_1a4->unk_5c(i);
            if (Other && Other != unk_104) {
                if ((Other->unk_80 - unk_104->unk_80).SizeSquared() < Square(fDetectionDistance)
                    && ((Other->unk_80 - unk_104->unk_80).SafeNormalInPlace()
                        | unk_104->unk_38c->unk_e0.Vector()) > fDemiAngle) {
                    StateOfDetect = 1;
                    Other->unk_af4_1 = 1;
                } else {
                    Other->unk_af4_1 = 0;
                }
            }
        }
        if (StateOfDetect != 1)
            StateOfDetect = 2;
        *(DWORD *)Result = 1;
    }
}

// Scaffolding for the link, not part of the unit.

void Escape(void *);
typedef void (ASGadHeartBeatSensor::*SensorNative)(FFrame &, void *const);

void Driver_1bd0e0(FVector *V, FVector *Out)
{
    Out[0] = V[0].SafeNormalInPlace();
    Out[1] = V[1].SafeNormalInPlace();
    SensorNative P = &ASGadHeartBeatSensor::execCheckForPawn;
    Escape(&P);
}
