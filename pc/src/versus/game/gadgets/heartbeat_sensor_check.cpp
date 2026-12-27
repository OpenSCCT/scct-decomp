// heartbeat_sensor_check.cpp -- ASGadHeartBeatSensor::execCheckForPawn (Versus)
//
// The script native SBase.SGadHeartBeatSensor.CheckForPawn, as the SBase native registration
// table names it. The member names are not recovered: every member is named by its offset.

#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/name.h"
#include "../../core/output_device.h"
#include "../../math/core_math.h"
#include "../../core/containers.h"
#include "gadgets.h"
#include "../../actor/controller.h"
#include "../pawn/spawns.h"
#include "../../actor/actor.h"
#include "../../script/frame.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

template <class T> inline T Square(const T A) { return A * A; }

class UObject;
class UStruct;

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
    TArray<ASBasePawn *> unk_5c;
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
    return GMath_Zero;
}

// ASGadHeartBeatSensor::execCheckForPawn
void ASGadHeartBeatSensor::execCheckForPawn(FFrame &Stack, void *const Result)
{
    Stack.Code++;

    if (Owner && ((ASBasePawn *)Owner)->SelectedGadget == this && ((ASBasePawn *)Owner)->WeaponLoaded) {
        StateOfDetect = 0;
        for (INT i = 0; i < ((UnkType_10abd0e0_List *)XLevel)->unk_5c.Num(); i++) {
            ASBasePawn *Other = ((UnkType_10abd0e0_List *)XLevel)->unk_5c(i);
            if (Other && Other != Owner) {
                if ((Other->Location - Owner->Location).SizeSquared() < Square(fDetectionDistance)
                    && ((Other->Location - Owner->Location).SafeNormalInPlace()
                        | ((ASBasePawn *)Owner)->Controller->Rotation.Vector()) > fDemiAngle) {
                    StateOfDetect = 1;
                    Other->bDetectedByHBS = 1;
                } else {
                    Other->bDetectedByHBS = 0;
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
