// versus_sbase_pawn_aiming.cpp -- the script natives that turn a pawn's head and arms
#include "versus_sbase_mission_types.h"

enum { LANORMAL, LAHOH };
enum { AAFULL, AAVERT, AAHOH, AABTW };

// Engine.SkeletalMesh
class USkeletalMesh : public UObject {
public:
    static UClass PrivateStaticClass;
};

// Engine.SkeletalMeshInstance; only what the natives use is named. The member names are invented.
class USkeletalMeshInstance : public UObject {
public:
    // Turns the bones of the mode from OriginalDir to ViewDir, within the angles in degrees.
    void SetAimMode(INT Mode, const FVector &ViewDir, const FVector &OriginalDir, FLOAT MinHoriAngle,
                    FLOAT MaxHoriAngle, FLOAT MinVertAngle, FLOAT MaxVertAngle);

    BYTE    unk_28[0x30c - 0x28];
    INT     AimMode;
    FLOAT   AimMinHoriAngle;
    FLOAT   AimMaxHoriAngle;
    FLOAT   AimMinVertAngle;
    FLOAT   AimMaxVertAngle;
    FVector AimViewDir;
    FVector AimOriginalDir;
};

// USkeletalMeshInstance::SetAimMode
void USkeletalMeshInstance::SetAimMode(INT Mode, const FVector &ViewDir, const FVector &OriginalDir,
                                       FLOAT MinHoriAngle, FLOAT MaxHoriAngle, FLOAT MinVertAngle,
                                       FLOAT MaxVertAngle)
{
    AimMode = Mode;
    AimViewDir = ViewDir;
    AimOriginalDir = OriginalDir;
    AimMinHoriAngle = MinHoriAngle * 0.017453f;
    AimMaxHoriAngle = MaxHoriAngle * 0.017453f;
    AimMinVertAngle = MinVertAngle * 0.017453f;
    AimMaxVertAngle = MaxVertAngle * 0.017453f;
}

// ASBasePawn::LookAt
void ASBasePawn::LookAt(INT Type, const FVector &ViewDir, const FVector &OriginalDir,
                        FLOAT MinHoriAngle, FLOAT MaxHoriAngle, FLOAT MinVertAngle,
                        FLOAT MaxVertAngle)
{
    if (Cast<USkeletalMesh>((UObject *)Mesh)) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance) {
            switch (Type) {
            case LANORMAL:
                Instance->SetAimMode(1, ViewDir, OriginalDir, MinHoriAngle, MaxHoriAngle,
                                     MinVertAngle, MaxVertAngle);
                break;
            case LAHOH:
                Instance->SetAimMode(3, ViewDir, OriginalDir, MinHoriAngle, MaxHoriAngle,
                                     MinVertAngle, MaxVertAngle);
                break;
            }
        }
    }
}

// ASBasePawn::execLookAt
void ASBasePawn::execLookAt(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Type);
    P_GET_VECTOR(ViewDir);
    P_GET_VECTOR(OriginalDir);
    P_GET_FLOAT(MinHoriAngle);
    P_GET_FLOAT(MaxHoriAngle);
    P_GET_FLOAT(MinVertAngle);
    P_GET_FLOAT(MaxVertAngle);
    P_FINISH;

    LookAt(Type, ViewDir, OriginalDir, MinHoriAngle, MaxHoriAngle, MinVertAngle, MaxVertAngle);
}

// ASBasePawn::AimAt
void ASBasePawn::AimAt(INT Type, const FVector &ViewDir, const FVector &OriginalDir,
                       FLOAT MinHoriAngle, FLOAT MaxHoriAngle, FLOAT MinVertAngle,
                       FLOAT MaxVertAngle)
{
    if (Cast<USkeletalMesh>((UObject *)Mesh)) {
        USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshInstance;
        if (Instance) {
            switch (Type) {
            case AAFULL:
                Instance->SetAimMode(6, ViewDir, OriginalDir, MinHoriAngle, MaxHoriAngle,
                                     MinVertAngle, MaxVertAngle);
                break;
            case AAVERT:
                Instance->SetAimMode(2, ViewDir, OriginalDir, MinHoriAngle, MaxHoriAngle,
                                     MinVertAngle, MaxVertAngle);
                break;
            case AAHOH:
                Instance->SetAimMode(4, ViewDir, OriginalDir, MinHoriAngle, MaxHoriAngle,
                                     MinVertAngle, MaxVertAngle);
                break;
            case AABTW:
                Instance->SetAimMode(5, ViewDir, OriginalDir, MinHoriAngle, MaxHoriAngle,
                                     MinVertAngle, MaxVertAngle);
                break;
            }
        }
    }
}

// ASBasePawn::execAimAt
void ASBasePawn::execAimAt(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Type);
    P_GET_VECTOR(ViewDir);
    P_GET_VECTOR(OriginalDir);
    P_GET_FLOAT(MinHoriAngle);
    P_GET_FLOAT(MaxHoriAngle);
    P_GET_FLOAT(MinVertAngle);
    P_GET_FLOAT(MaxVertAngle);
    P_FINISH;

    AimAt(Type, ViewDir, OriginalDir, MinHoriAngle, MaxHoriAngle, MinVertAngle, MaxVertAngle);
}

// Scaffolding for the link, not part of the unit.
void RegisterNative(Native Function);
void Driver_Aiming()
{
    RegisterNative((Native)&ASBasePawn::execLookAt);
    RegisterNative((Native)&ASBasePawn::execAimAt);
}
