// versus_strategic_map_team_mate.cpp -- where a team mate stands on the strategic map
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_strategic_map_layout.h"
#include "versus_core_math.h"

extern "C" {
double __cdecl tan(double Angle);
double __cdecl acos(double Value);
double __cdecl sqrt(double Value);
}

#define PI 3.1415926535897932f
#define MAP_DEPTH 262144.f          // half the height the map picture covers; name invented

// FAKEMATCH: the original is the inline constructor of versus_core_math.h, which the compiler leaves
// a call in execUpdateTeamMate. With one definition it expands the second of the two calls there
// (68.51% with versus_program_size_link.cpp).
__declspec(noinline) inline FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ,
    const FPlane &InW)
{
    M[0][0] = InX.X; M[0][1] = InX.Y; M[0][2] = InX.Z; M[0][3] = InX.W;
    M[1][0] = InY.X; M[1][1] = InY.Y; M[1][2] = InY.Z; M[1][3] = InY.W;
    M[2][0] = InZ.X; M[2][1] = InZ.Y; M[2][2] = InZ.Z; M[2][3] = InZ.W;
    M[3][0] = InW.X; M[3][1] = InW.Y; M[3][2] = InW.Z; M[3][3] = InW.W;
}

// Engine.TexRotator
class UTexRotator : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE     unk_2c[0x9c - sizeof(UMaterial)];
    FRotator Rotation;
};

// UStrategicMap::execUpdateTeamMate: moves a team mate's marker over the map picture. The result
// tells whether the team mate is on the floor shown and inside the picture.
void UStrategicMap::execUpdateTeamMate(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UGUIImage, TeamMateImage);
    P_GET_OBJECT(APlayerController, PlayerController);
    P_GET_OBJECT(UGUIImage, StrategicMapImage);
    P_GET_VECTOR(TeamMatePosition);
    P_GET_ROTATOR(TeamMateRotation);
    P_FINISH;

    *(UBOOL *)Result = 1;

    // The floor below the first one that lies above the team mate.
    INT Floor = 1;
    ALevelInfo *Level = PlayerController->Level;
    for (; Floor < Level->MapFloors.Num(); Floor++)
        if (!(Level->MapFloors(Floor).FloorZ < TeamMatePosition.Z))
            break;
    if (Floor - 1 != FloorIndex) {
        *(UBOOL *)Result = 0;
        return;
    }

    UTexture *FloorMap = Level->MapFloors(FloorIndex).FloorMapTexture;
    FLOAT USize = (FLOAT)FloorMap->MaterialUSize();
    FLOAT VSize = (FLOAT)FloorMap->MaterialVSize();

    FMatrix WorldToMap = FTranslationMatrix(-Level->SnapshotCamera.Position);
    FMatrix Axes = GIdentityMatrix;
    Axes.M[0][0] = Level->SnapshotCamera.RotationRow0.X;
    Axes.M[0][1] = Level->SnapshotCamera.RotationRow0.Y;
    Axes.M[0][2] = Level->SnapshotCamera.RotationRow0.Z;
    Axes.M[1][0] = Level->SnapshotCamera.RotationRow1.X;
    Axes.M[1][1] = Level->SnapshotCamera.RotationRow1.Y;
    Axes.M[1][2] = Level->SnapshotCamera.RotationRow1.Z;
    Axes.M[2][0] = Level->SnapshotCamera.RotationRow2.X;
    Axes.M[2][1] = Level->SnapshotCamera.RotationRow2.Y;
    Axes.M[2][2] = Level->SnapshotCamera.RotationRow2.Z;
    WorldToMap *= Axes;
    WorldToMap *= FMatrix(FPlane(0.f, 0.f, 1.f, 0.f), FPlane(1.f, 0.f, 0.f, 0.f),
        FPlane(0.f, 1.f, 0.f, 0.f), FPlane(0.f, 0.f, 0.f, 1.f));

    FLOAT HalfWidth = (FLOAT)tan(Level->SnapshotCamera.FOV * PI / 360.f)
        * Level->SnapshotCamera.TargetDistance;
    FMatrix Projection = FOrthographicMatrix(HalfWidth, HalfWidth, 0.5f / MAP_DEPTH,
        MAP_DEPTH);
    FMatrix WorldToScreen = WorldToMap * Projection;

    FPlane Dot = WorldToScreen.TransformFPlane(FPlane(TeamMatePosition, 1.f));
    Dot.X = (Dot.X + 1.f) * 0.5f;
    Dot.Y = 0.5f - Dot.Y * 0.5f;
    TeamMateImage->WinLeft = StrategicMapImage->ActualWidth() * Dot.X
        + StrategicMapImage->ActualLeft() - TeamMateImage->ActualWidth() * 0.5f;
    TeamMateImage->WinTop = (StrategicMapImage->ActualHeight() * Dot.Y
        + StrategicMapImage->ActualTop()) - TeamMateImage->ActualHeight() * 0.5f;

    FCoords Coords;
    Coords = GMath.UnitCoords / TeamMateRotation;
    FPlane Tip = WorldToScreen.TransformFPlane(
        FPlane(Coords.XAxis * 1000.f + TeamMatePosition, 1.f));
    FLOAT DeltaY = 0.5f - Tip.Y * 0.5f - Dot.Y;
    // The bytes keep the horizontal offset in the variable that held the map's height.
    VSize = ((Tip.X + 1.f) * 0.5f - Dot.X) / VSize * USize;
    FLOAT Scale = 1.f / (FLOAT)sqrt(DeltaY * DeltaY + VSize * VSize);
    FLOAT Angle = (FLOAT)acos(Scale * VSize) * (32768.f / PI);
    if (Scale * DeltaY >= 0.f)
        Angle = -Angle;
    UTexRotator *Rotator = Cast<UTexRotator>(TeamMateImage->Image);
    if (Rotator)
        Rotator->Rotation.Yaw = (INT)Angle;

    if (Dot.X < 0.f || Dot.X > 1.f || Dot.Y < 0.f || Dot.Y > 1.f)
        *(UBOOL *)Result = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(Native);

void Driver_TeamMate()
{
    Escape((Native)&UStrategicMap::execUpdateTeamMate);
}
