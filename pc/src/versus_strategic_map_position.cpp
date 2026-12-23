// versus_strategic_map_position.cpp -- where the player stands on the strategic map
#include "versus_strategic_map_layout.h"

extern "C" {
double __cdecl tan(double Angle);
double __cdecl acos(double Value);
double __cdecl sqrt(double Value);
}

#define PI 3.1415926535897932f
#define MAP_DEPTH 262144.f          // half the height the map picture covers; name invented

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords operator/(const FRotator &R) const;
};

struct FGlobalMath {
    FCoords UnitCoords;
};

extern FGlobalMath GMath;

// Engine.TexRotator
class UTexRotator : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE     unk_2c[0x9c - sizeof(UMaterial)];
    FRotator Rotation;
};

// Cast<UTexRotator>: out of line in retail
template<> __declspec(noinline) inline UTexRotator *Cast<UTexRotator>(UObject *Object)
{
    if (Object)
        for (UStruct *C = Object->Class; C; C = C->GetSuperStruct())
            if (C == UTexRotator::StaticClass())
                return (UTexRotator *)Object;
    return 0;
}

// UStrategicMap::execUpdateStrategicMapPosition: picks the floor the pawn is on and moves the
// marker over the map picture to where it stands, turned the way it looks
void UStrategicMap::execUpdateStrategicMapPosition(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(UGUIImage, YouAreHereDot);
    P_GET_OBJECT(APlayerController, PlayerController);
    P_GET_OBJECT(UGUIImage, StrategicMapImage);
    P_FINISH;

    YouAreHereDot->bVisible = 0;
    bool bOnFloor = true;
    StrategicMapImage->bVisible = 0;
    if (PlayerController && PlayerController->Level && PlayerController->Level->MapFloors.Num()) {
        if (!PlayerController->Pawn) {
            StrategicMapImage->bVisible = 1;
            if (DesiredFloorIndex == -1)
                FloorIndex = 0;
            else
                FloorIndex = DesiredFloorIndex;
            return;
        }

        FLOAT PawnZ = PlayerController->Pawn->Location.Z;
        for (FloorIndex = 1; FloorIndex < PlayerController->Level->MapFloors.Num(); FloorIndex++)
            if (!(PlayerController->Level->MapFloors(FloorIndex).FloorZ < PawnZ))
                break;
        FloorIndex--;
        if (DesiredFloorIndex != -1) {
            if (DesiredFloorIndex != FloorIndex)
                bOnFloor = false;
            FloorIndex = DesiredFloorIndex;
        }

        ALevelInfo *Level = PlayerController->Level;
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

        FPlane Dot = WorldToScreen.TransformFPlane(FPlane(PlayerController->Pawn->Location, 1.f));
        Dot.X = (Dot.X + 1.f) * 0.5f;
        Dot.Y = 0.5f - Dot.Y * 0.5f;
        YouAreHereDot->WinLeft = StrategicMapImage->ActualWidth() * Dot.X
            + StrategicMapImage->ActualLeft() - YouAreHereDot->ActualWidth() * 0.5f;
        YouAreHereDot->WinTop = (StrategicMapImage->ActualHeight() * Dot.Y
            + StrategicMapImage->ActualTop()) - YouAreHereDot->ActualHeight() * 0.5f;

        FCoords Coords;
        if (PlayerController->IsInState(NAME_s_UseObject_StickyCam))
            Coords = GMath.UnitCoords / PlayerController->Pawn->Rotation;
        else
            Coords = GMath.UnitCoords / PlayerController->Rotation;
        FPlane Tip = WorldToScreen.TransformFPlane(
            FPlane(Coords.XAxis * 1000.f + PlayerController->Pawn->Location, 1.f));
        FLOAT DeltaY = 0.5f - Tip.Y * 0.5f - Dot.Y;
        // The bytes keep the horizontal offset in the variable that held the map's height.
        VSize = ((Tip.X + 1.f) * 0.5f - Dot.X) / VSize * USize;
        FLOAT Scale = 1.f / (FLOAT)sqrt(DeltaY * DeltaY + VSize * VSize);
        FLOAT Angle = (FLOAT)acos(Scale * VSize) * (32768.f / PI);
        if (Scale * DeltaY >= 0.f)
            Angle = -Angle;
        UTexRotator *Rotator = Cast<UTexRotator>(YouAreHereDot->Image);
        if (Rotator)
            Rotator->Rotation.Yaw = (INT)Angle;

        if (bOnFloor && !(Dot.X < 0.f) && !(Dot.X > 1.f) && !(Dot.Y < 0.f) && !(Dot.Y > 1.f))
            YouAreHereDot->bVisible = 1;
        else
            YouAreHereDot->bVisible = 0;
        StrategicMapImage->bVisible = 1;
    } else
        FloorIndex = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(Native);
void Escape(void *);

void Driver_StrategicMap()
{
    UBOOL (AActor::*Test)(FName) = &AActor::IsInState;
    Escape(&Test);
    Escape((Native)&UStrategicMap::execUpdateStrategicMapPosition);
}
