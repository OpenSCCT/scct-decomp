// hud_ruler.cpp -- the scale of the in-game display that shows the direction
#include "in_game_menus.h"
#include "widget_access.h"
#include "../core/app_text.h"
#include "../game/mission/echelon_level_info.h"

// CRuler::Open -- finds the scale and the two parts of it. The name is invented.
bool CRuler::Open(magma::Package *Package)
{
    if (!Package)
        return false;
    Scale = FindArea(Package, "A_Ruler");
    if (Scale) {
        Direction = FindChild(Scale, "direction");
        Image = FindChild(Scale, "I_ruler");
    }
    return true;
}

// What a child shows, for one that shows a text.
inline magma::Text *GetTextOf(magma::Child *Child)
{
    return (magma::Text *)Child->content;
}

// CRuler::Draw -- shows the part of the scale around an angle of 0 to 1. Width is that of the screen. The name is
// invented.
bool CRuler::Draw(const magma::Region *Limits, FLOAT Angle, INT Width)
{
    if (!Width)
        return false;
    if (((CMenuManagerParts *)Manager)->GetEngine()->IsSplitScreen())
        Width *= 2;
    INT Total = Width * 8;
    INT Half = Width / 2;
    INT Position = (INT)(Total * Angle) + Half;
    if (Position > Total)
        Position -= Total;
    if (Position < 0)
        Position = -Position;
    INT Section = Position / Width;
    INT Left = Width - Position % Width;
    if (Direction && Direction->content) {
        GetTextOf(Direction)->SetText(
            Localize(L"COMMON", *FString::Printf(L"Orientation[%i]", Section), L"Localization\\InGameMenus", 0, 0, 1));
        magma::Region Bounds;
        Direction->content->GetBounds(Bounds);
        Direction->SetVisible(Left > Limits->left && Left < Limits->right - Bounds.GetWidth());
        if (Left > Limits->left && Left < Limits->right - Bounds.GetWidth()) {
            magma::Keyframe *Key = Direction->content->keyframe;
            magma::Point Place;
            if (Key)
                Key->GetPosition(Place);
            Place.x = Left - Limits->left;
            if (Key)
                Key->SetPosition(Place);
        }
    }
    if (Image && Image->content) {
        magma::ImageKeyframe *Key = (magma::ImageKeyframe *)Image->content->keyframe;
        if (Key)
            Key->SetOffsetX(Half * Angle);
    }
    return true;
}

// CInGameMenusManager::DrawRuler -- shows the direction in which the player looks. The name is invented.
bool CInGameMenusManager::DrawRuler(const magma::Region *Limits)
{
    APlayerController *Player = GetController();
    if (!Player)
        return false;
    INT Width = 640;
    if (GetInteraction() && GetInteraction()->GetViewport())
        Width = GetInteraction()->GetViewport()->SizeX;
    INT Yaw = Player->Rotation.Yaw;
    if (Player->Rotation.Roll > 32766) {
        INT Turned = (Yaw - 32768) & 65535;
        if (Turned > 32767)
            Turned -= 65536;
        Player->Rotation.Yaw = Turned;
    }
    AEchelonLevelInfo *Level = (AEchelonLevelInfo *)Player->Level;
    if (Level && Level->MapCompass)
        Yaw -= ((AActor *)Level->MapCompass)->Rotation.Yaw;
    Ruler.Draw(Limits, (Yaw & 65535) * (1.0f / 65535.0f), Width);
    return true;
}
