// merc_hud_reticule.cpp -- the mercenary's HUD page: the reticule

#include "../build.h"
#include "../game/sbase_classes.h"
#include "player_hud_classes.h"
#include "../game/hud/hud_objective_types.h"
#include "../magma/inline_lookups.h"
#include "../object/stock_class_objects.h"

const TCHAR GEmptyString[] = L"";

extern "C" INT __cdecl _wcsicmp(const TCHAR *Left, const TCHAR *Right);
inline UBOOL FString::operator!=(const FString &Other) const
{
    return _wcsicmp(**this, *Other) != 0;
}

static inline MgmContent *GetContent(MgmChild *Child)
{
    return Child->Content;
}

// MercHud::UpdateReticule
void MercHud::UpdateReticule()
{
    ASPAWNDEFENSE *Pawn = static_cast<ASPAWNDEFENSE *>(Controller->Pawn);
    if (Pawn) {
        UBOOL Laser = 0;
        if (Pawn->TorcheLaser)
            Laser = Pawn->TorcheLaser->bInUse;
        if (Pawn->WeaponLoaded && !Laser && !Controller->bNoReticule) {
            ASWeaponDefense *Weapon = static_cast<ASWeaponDefense *>(Pawn->MyWeapon);
            if (Weapon) {
                if (Weapon->IsA(&ASWeaponDefense_Uzi_PrivateStaticClass))
                    WeaponReticule = FindMgmArea(Package, "MERC_reticule_uzi");
                else if (Weapon->IsA(&ASWeaponDefense_Shotgun_PrivateStaticClass))
                    WeaponReticule = FindMgmArea(Package, "MERC_reticule_shotgun");
                else if (Weapon->IsA(&ASWeaponDefense_PrivateStaticClass))
                    WeaponReticule = FindMgmArea(Package, "MERC_reticule");

                if (!WeaponReticule->Visible)
                    WeaponReticule->SetVisible(1, 1);
                if (!Reticule->Visible)
                    Reticule->SetVisible(1, 1);
                MgmImageRegion Bounds;
                Bounds.Left = 0;
                Bounds.Right = 0;
                Bounds.Top = 0;
                Bounds.Bottom = 0;
                MgmPoint Position;

                MgmKeyframe *Anchor = GetContent(Page->GetChild("Reticule"))->GetKeyframe();
                Reticule->GetBounds(Bounds);
                Position.X = Hud->SpotReticule.X - (Bounds.Right - Bounds.Left) / 2;
                Position.Y = Hud->SpotReticule.Y - (Bounds.Bottom - Bounds.Top) / 2;
                Anchor->SetPosition(Position);

                MgmKeyframe *Marker = GetContent(Reticule->GetChild("Reticule"))->GetKeyframe();
                Marker->StateColor = Controller->fDateLastShootedPawn + 0.4 > Controller->GetLevel()->TimeSeconds
                    ? 0xff0000ff : 0xffffffff;
                FLOAT Spread = Weapon->GetAccuracy() / (Weapon->MaxDispersion - Weapon->MinDispersion);
                WeaponReticule->SetFrame((INT)(Spread * 10), 1);
                FLOAT Time = (INT)Controller->GetLevel()->TimeSeconds;
                if (Time < Hud->LeftArrowTime) {
                    if (!Sound[2]->Visible) {
                        Sound[2]->SetVisible(1, 1);
                        Sound[2]->SetFrame(0, 1);
                        Sound[2]->SetPlaying(1);
                    }
                } else if (Sound[2]->Visible) {
                    Sound[2]->SetVisible(0, 1);
                }
                if (Time < Hud->RightArrowTime) {
                    if (!Sound[3]->Visible) {
                        Sound[3]->SetVisible(1, 1);
                        Sound[3]->SetFrame(0, 1);
                        Sound[3]->SetPlaying(1);
                    }
                } else if (Sound[3]->Visible) {
                    Sound[3]->SetVisible(0, 1);
                }
                if (Time < Hud->TopArrowTime) {
                    if (!SoundUp->Visible)
                        SoundUp->Visible = 1;
                } else if (SoundUp->Visible) {
                    SoundUp->Visible = 0;
                }
                if (Time < Hud->BottomArrowTime) {
                    if (!SoundDown->Visible)
                        SoundDown->Visible = 1;
                } else if (SoundDown->Visible) {
                    SoundDown->Visible = 0;
                }
                if (Time < Hud->ForwardArrowTime) {
                    if (!Sound[0]->Visible) {
                        Sound[0]->SetVisible(1, 1);
                        Sound[0]->SetFrame(0, 1);
                        Sound[0]->SetPlaying(1);
                    }
                } else if (Sound[0]->Visible) {
                    Sound[0]->SetVisible(0, 1);
                }
                if (Time < Hud->BackwardArrowTime) {
                    if (!Sound[1]->Visible) {
                        Sound[1]->SetVisible(1, 1);
                        Sound[1]->SetFrame(0, 1);
                        Sound[1]->SetPlaying(1);
                    }
                } else if (Sound[1]->Visible) {
                    Sound[1]->SetVisible(0, 1);
                }
            }
        } else if (Reticule->Visible) {
            Reticule->SetVisible(0, 1);
        }
    }
    if (Hud->ReticuleMessage.Message != "") {
        if (!ReticuleMessageChild->Visible)
            ReticuleMessageChild->Visible = 1;
        ULevel *Level = Controller->GetLevel();
        if (Hud->ReticuleMessage.StartedTime + Hud->ReticuleMessage.StayInStackTime < Level->TimeSeconds) {
            if (Hud->ReticuleMessage.Message == " ")
                Hud->ReticuleMessage.SetMessage("");
            else
                Hud->ReticuleMessage.SetMessage(" ");
            Hud->ReticuleMessage.StayInStackTime = 0;
            Hud->ReticuleMessage.StartedTime = Level->TimeSeconds;
            Hud->ReticuleMessage.prio = 1;
        }
        MgmPoint Position;
        Position.X = Hud->SpotReticule.X - 320;
        Position.Y = Hud->SpotReticule.Y - 240;
        ReticuleMessageKeyframe->SetPosition(Position);
        ReticuleMessage = Hud->ReticuleMessage.Message;
        ReticuleMessageText->SetText(*ReticuleMessage);
    } else {
        ReticuleMessageChild->Visible = 0;
    }
}
