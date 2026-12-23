// versus_hud_merc_binocular_update.cpp -- the range, zoom, sights and breath gauge of the mercenary's sniper view
#include "versus_hud_page_actors.h"
#include "versus_mgm_device_pages.h"
#include "versus_mgm_files.h"
#include "versus_mgm_children.h"
#include "versus_mgm_contents.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline DOUBLE appSqrt(DOUBLE Value)
{
    return sqrt(Value);
}

inline void MgmArea::SetFrame(INT Frame, bool bUpdate)
{
    SetTime(Frame * MillisecondsPerFrame * 0.001f, bUpdate);
}

static inline ULevel *GetLevel(AActor *Actor)
{
    return Actor->XLevel;
}
// FAKEMATCH: the original is the point class of the keyframes, built without clearing its coordinates
struct AxisPoint {
    short X, Y;
};

// MercBinocularHudPage::OnTick
bool MercBinocularHudPage::OnTick(MgmPage *Shown, FLOAT DeltaSeconds)
{
    if (Controller->Pawn && static_cast<ASBasePawn *>(Controller->Pawn)->MyWeapon && static_cast<ASBasePawn *>(Controller->Pawn)->MyWeapon->Mesh) {
        static_cast<ASBasePawn *>(Controller->Pawn)->MyWeapon->Mesh->MeshGetInstance(static_cast<ASBasePawn *>(Controller->Pawn)->MyWeapon);
        INT Bone = static_cast<USkeletalMeshInstance *>(static_cast<ASBasePawn *>(Controller->Pawn)->MyWeapon->MeshInstance)
                       ->FindBoneIndex(NAME_FX);
        FCoords Coords = static_cast<USkeletalMeshInstance *>(static_cast<ASBasePawn *>(Controller->Pawn)->MyWeapon->MeshInstance)
                             ->GetBoneCoords(Bone < 0 ? 0 : Bone, 1);
        FCheckResult Hit(1.0f);
        GetLevel(Controller)->SingleLineCheck(Hit, static_cast<ASBasePawn *>(Controller->Pawn)->MyWeapon,
                                            Coords.Origin + Coords.XAxis * 15000.0f, Coords.Origin,
                                            0xc00bf, GMath_Zero);
        FLOAT Range = 0.0f;
        if (Hit.Time != 1.0)
            Range = (Hit.Location - Coords.Origin).Size();
        INT Meters = INT(Range * Hud->fDistanceUnit);
        INT Fraction = INT(Range - Meters / Hud->fDistanceUnit);
        DistanceText = FString::Printf(L"%02i.%02i", Meters, Fraction);
        Distance->SetText(*DistanceText);
    }

    INT Level = INT(Controller->fBinocularVisionFOV * 0.1f);
    if (Level != ZoomLevel) {
        if (Level < ZoomLevel)
            Frame->SetFrame(10, 1);
        else
            Frame->SetFrame(20, 1);
        Frame->SetPlaying(1);
        if (Level == 1)
            ZoomValue->SetText(ZoomLabels[0]);
        else if (Level == 2)
            ZoomValue->SetText(ZoomLabels[1]);
        else
            ZoomValue->SetText(ZoomLabels[2]);
        ZoomLevel = Level;
    }

    if (Controller->fDateLastShootedPawn + 0.4 > Controller->XLevel->TimeSeconds) {
        Sights->Color[0] = 0xff0000ff;
        Sights->Color[1] = 0xff0000ff;
        Sights->Color[2] = 0xff0000ff;
        Sights->Color[3] = 0xff0000ff;
    } else {
        Sights->Color[0] = 0xff44b2fd;
        Sights->Color[1] = 0xff44b2fd;
        Sights->Color[2] = 0xff44b2fd;
        Sights->Color[3] = 0xff44b2fd;
    }
    if (!Controller->bHoldBreath) {
        Position.X = static_cast<short>(Hud->SpotReticule.X - HalfWidth);
        Position.Y = static_cast<short>(Hud->SpotReticule.Y - HalfHeight);
        Sights->SetPosition(Position);
        AxisPoint Axis;
        Axis.X = static_cast<short>(Hud->SpotReticule.X);
        Axis.Y = 0;
        VerticalAxis->SetPosition(reinterpret_cast<MgmPoint &>(Axis));
        Axis.X = 0;
        Axis.Y = static_cast<short>(Hud->SpotReticule.Y);
        HorizontalAxis->SetPosition(reinterpret_cast<MgmPoint &>(Axis));
    } else {
        Position.X = static_cast<short>(320 - HalfWidth);
        Position.Y = static_cast<short>(240 - HalfHeight);
        Sights->SetPosition(Position);
        MgmPoint Axis;
        Axis.X = 320;
        Axis.Y = 0;
        VerticalAxis->SetPosition(Axis);
        Axis.X = 0;
        Axis.Y = 240;
        HorizontalAxis->SetPosition(Axis);
    }

    BreathGauge->SetFrame(INT((5.0f - Controller->BinocularHoldBreathTime) * 4.0f), 1);
    BreathGauge->SetPlaying(0);
    UpdateAlert();
    UpdateSpeak();
    UpdateReticuleMessage();
    if (PlayerProfile && PlayerProfile->bKeyboardConfigHasChanged && Page->Visible) {
        RefreshKeyBindings();
        PlayerProfile->bKeyboardConfigHasChanged = 0;
    }
    return false;
}
