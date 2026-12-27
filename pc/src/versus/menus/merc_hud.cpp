// merc_hud.cpp -- the mercenary's HUD page

#include "../build.h"
#include "../core/arrays.h"
#include "player_hud_classes.h"
#include "../game/pawn/pawn_action_events.h"
#include "../game/hud/hud_objective_types.h"
#include "../render/scene_level_types.h"
#include "mgm_audio.h"
#include "../engine/stats_arrays.h"
#include "../game/mission/persistent_data.h"
#include "mgm_hud_context.h"
#include "../game/mission/player_profile.h"
#include "../core/fstring_destructor.inl"

// ASHud::eventStopHudPerturbation
inline void ASHud::eventStopHudPerturbation()
{
    ProcessEvent(FindFunctionChecked(NAME_StopHudPerturbation, 0), 0, 0);
}

TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Source);
INT appStricmp(const TCHAR *Left, const TCHAR *Right);
ANSICHAR *appToAnsi(const TCHAR *Source, ANSICHAR *Destination);

// GetContent
static inline MgmContent *GetContent(MgmChild *Child)
{
    return Child->Content;
}

// GetImageContent
static inline MgmImage *GetImageContent(MgmChild *Child)
{
    return static_cast<MgmImage *>(GetContent(Child));
}

// GetTextContent
static inline MgmText *GetTextContent(MgmChild *Child)
{
    return static_cast<MgmText *>(GetContent(Child));
}

// HideChild
static inline void HideChild(MgmChild *Child)
{
    Child->Visible = 0;
}

// MgmArea::SetFrame
void MgmArea::SetFrame(INT Frame, bool bUpdate)
{
    SetTime(MillisecondsPerFrame * Frame * 0.001f, bUpdate);
}

// MercHud::SetAlertVisible
void MercHud::SetAlertVisible(BYTE Visible)
{
    if (Visible) {
        if (!MessageAlert->Visible) {
            MessageAlert->SetVisible(1, 1);
            MessageAlert->SetTime(0.0f, 1);
            MessageAlert->SetPlaying(1);
        }
    } else if (MessageAlert->Visible) {
        MessageAlert->SetVisible(0, 1);
    }
}

// MercHud::UpdateStickShock
void MercHud::UpdateStickShock()
{
    if (static_cast<ASBasePawn *>(Pawn)->bStickyShocking) {
        if (static_cast<ASBasePawn *>(Pawn)->bStickyShockedInTheHead) {
            if (!StickShock->Visible) {
                StickShock->SetVisible(1, 1);
                StickShock->SetFrame(60, 1);
                StickShock->SetPlaying(1);
            }
        } else if (!StickShock2->Visible) {
            StickShock2->SetVisible(1, 1);
            StickShock2->SetFrame(60, 1);
            StickShock2->SetPlaying(1);
        }
    } else {
        if (StickShock->Visible)
            StickShock->SetVisible(0, 1);
        if (StickShock2->Visible)
            StickShock2->SetVisible(0, 1);
    }
}

// MercHud::UpdateExtinguisher
bool MercHud::UpdateExtinguisher()
{
    if (Hud->bProjection) {
        if (!Extinguisher->Visible) {
            Extinguisher->SetVisible(1, 1);
            Extinguisher->SetFrame(0, 1);
            Extinguisher->SetPlaying(1);
        }
        return true;
    }
    if (Hud->bNeigeDisp) {
        if (Hud->TimeStopProj + Hud->TimeSnowToStay < Controller->XLevel->TimeSeconds) {
            if (!Extinguisher->Playing && Extinguisher->GetFrame() <= 12) {
                Extinguisher->SetFrame(13, 1);
                Extinguisher->SetPlaying(1);
            }
        } else {
            if (LastProjectionStop != Hud->TimeStopProj) {
                if (GasMask->Visible && GasMaskActive)
                    GasMaskActive = false;
                LastProjectionStop = Hud->TimeStopProj;
            }
            Extinguisher->SetFrame(12, 1);
        }
        return true;
    }
    Extinguisher->SetVisible(0, 1);
    Extinguisher->SetPlaying(0);
    return false;
}

// MercHud::UpdateMovement
void MercHud::UpdateMovement()
{
    if (Pawn->bIsCrouched) {
        if (!MoveMerc->Playing && MoveMerc->GetFrame() <= 10) {
            MoveMerc->SetFrame(10, 1);
            MoveMerc->SetPlaying(1);
        }
    } else if (!MoveMerc->Playing && (MoveMerc->GetFrame() >= 14 || !MoveMerc->GetFrame())) {
        MoveMerc->SetFrame(0, 1);
        MoveMerc->SetPlaying(1);
    }
}

// MercHud::InitResources
void MercHud::InitResources()
{
    if (Controller)
        Pawn = static_cast<ASBasePawn *>(Controller->Pawn);
    ShutdownActive = 0;
    PerturbationActive = 0;
    Hud->bPerturbation = 0;

    Reticule = FindMgmArea(Package, "A_Reticule");
    MgmArea *Weapon = FindMgmArea(Package, "MERC_reticule");
    Weapon->SetVisible(0, 1);
    Weapon = FindMgmArea(Package, "MERC_reticule_uzi");
    Weapon->SetVisible(0, 1);
    Weapon = FindMgmArea(Package, "MERC_reticule_shotgun");
    Weapon->SetVisible(0, 1);
    SoundUp = FindMgmChild(Reticule, "arrowSoundUp");
    SoundDown = FindMgmChild(Reticule, "arrowSoundDown");
    Sound[0] = FindMgmArea(Package, "Son2");
    Sound[1] = FindMgmArea(Package, "Son3");
    Sound[2] = FindMgmArea(Package, "Son4");
    Sound[3] = FindMgmArea(Package, "Son");
    HideChild(SoundUp);
    HideChild(SoundDown);
    Sound[0]->SetVisible(0, 1);
    Sound[1]->SetVisible(0, 1);
    Sound[2]->SetVisible(0, 1);
    Sound[3]->SetVisible(0, 1);

    AmmoStock = FindMgmArea(Package, "A_AmmoStock");
    AmmoStockText = GetTextContent(FindMgmChild(AmmoStock, "TextAmmoStock"));
    ReticuleMessageChild = FindMgmChild(FindMgmArea(Package, "A_MessageReticule"), "messageReticule");
    ReticuleMessageText = GetTextContent(ReticuleMessageChild);
    ReticuleMessage = "";
    ReticuleMessageText->SetText((TCHAR *)*ReticuleMessage);
    ReticuleMessageKeyframe = GetContent(ReticuleMessageChild)->GetKeyframe();
    MessageAlert = FindMgmArea(Package, "A_MessageAlert");

    InteractionMine = FindMgmArea(Package, "A_InteractionMine");
    MineButtonImage = static_cast<MgmImageKeyframe *>(GetContent(FindMgmChild(InteractionMine, "PC_Button"))->GetKeyframe());
    MineButton = FindMgmChild(InteractionMine, "A_Button");
    TArray<MgmChild *> &Labels = MineLabels;
    Labels.ArrayNum = 0;
    Labels.AddItem(FindMgmChild(InteractionMine, "textMine1"));
    Labels.AddItem(FindMgmChild(InteractionMine, "textMine2"));
    Labels.AddItem(FindMgmChild(InteractionMine, "textMine3"));
    Labels.AddItem(FindMgmChild(InteractionMine, "textMine4"));
    Labels.AddItem(FindMgmChild(InteractionMine, "textMine5"));
    InteractionMine->SetVisible(0, 1);

    Radar = FindMgmArea(Package, "A_Radar");
    AlarmCount = 0;
    TArray<MgmChild *> &RadarAlarmIcons = AlarmIcons;
    RadarAlarmIcons.ArrayNum = 0;
    TArray<MgmChild *> &RadarAlarmIconsHigher = AlarmIconsHigher;
    RadarAlarmIconsHigher.ArrayNum = 0;
    TArray<MgmChild *> &RadarAlarmIconsLower = AlarmIconsLower;
    RadarAlarmIconsLower.ArrayNum = 0;
    TArray<MgmChild *> &RadarAlarmArrows = AlarmArrows;
    RadarAlarmArrows.ArrayNum = 0;
    RadarAlarmIcons.AddItem(FindMgmChild(Radar, "IconAlarm1"));
    RadarAlarmIconsHigher.AddItem(FindMgmChild(Radar, "IconAlarm1Higher"));
    RadarAlarmIconsLower.AddItem(FindMgmChild(Radar, "IconAlarm1Lower"));
    RadarAlarmArrows.AddItem(FindMgmChild(Radar, "IconAlarmArrow1"));
    RadarAlarmIcons.AddItem(FindMgmChild(Radar, "IconAlarm2"));
    RadarAlarmIconsHigher.AddItem(FindMgmChild(Radar, "IconAlarm2Higher"));
    RadarAlarmIconsLower.AddItem(FindMgmChild(Radar, "IconAlarm2Lower"));
    RadarAlarmArrows.AddItem(FindMgmChild(Radar, "IconAlarmArrow2"));
    RadarAlarmIcons.AddItem(FindMgmChild(Radar, "IconAlarm3"));
    RadarAlarmIconsHigher.AddItem(FindMgmChild(Radar, "IconAlarm3Higher"));
    RadarAlarmIconsLower.AddItem(FindMgmChild(Radar, "IconAlarm3Lower"));
    RadarAlarmArrows.AddItem(FindMgmChild(Radar, "IconAlarmArrow3"));
    RadarAlarmIcons.AddItem(FindMgmChild(Radar, "IconAlarm4"));
    RadarAlarmIconsHigher.AddItem(FindMgmChild(Radar, "IconAlarm4Higher"));
    RadarAlarmIconsLower.AddItem(FindMgmChild(Radar, "IconAlarm4Lower"));
    RadarAlarmArrows.AddItem(FindMgmChild(Radar, "IconAlarmArrow4"));
    RadarAlarmIcons.AddItem(FindMgmChild(Radar, "IconAlarm5"));
    RadarAlarmIconsHigher.AddItem(FindMgmChild(Radar, "IconAlarm5Higher"));
    RadarAlarmIconsLower.AddItem(FindMgmChild(Radar, "IconAlarm5Lower"));
    RadarAlarmArrows.AddItem(FindMgmChild(Radar, "IconAlarmArrow5"));
    for (INT i = 0; i < 5; ++i) {
        HideChild(RadarAlarmIcons(i));
        HideChild(RadarAlarmIconsHigher(i));
        HideChild(RadarAlarmIconsLower(i));
        HideChild(RadarAlarmArrows(i));
    }

    GasMask = FindMgmArea(Package, "A_MaskGas");
    GasGauge = FindMgmArea(Package, "A_Jauge_Gaz");
    RespirationMask = FindMgmArea(Package, "A_RespirationMask");
    RespirationMask2 = FindMgmArea(Package, "A_RespirationMask02");

    SelfPackPage = FindMgmArea(Package, "A_BackPackSelf");
    SelfPackPage->SetVisible(0, 1);
    SelfPackText[0] = GetTextContent(FindMgmChild(SelfPackPage, "self1"));
    SelfPackText[1] = GetTextContent(FindMgmChild(SelfPackPage, "self2"));
    SelfPackText[2] = GetTextContent(FindMgmChild(SelfPackPage, "self3"));
    SelfPackText[3] = GetTextContent(FindMgmChild(SelfPackPage, "self4"));
    SelfPackLabels[0] = "0";
    SelfPackLabels[1] = "0";
    SelfPackLabels[2] = "0";
    SelfPackLabels[3] = "0";
    SelfPackIcons[0] = GetImageContent(FindMgmChild(SelfPackPage, "Ico1"));
    SelfPackIcons[1] = GetImageContent(FindMgmChild(SelfPackPage, "Ico2"));
    SelfPackIcons[2] = GetImageContent(FindMgmChild(SelfPackPage, "Ico3"));
    SelfPackIcons[3] = GetImageContent(FindMgmChild(SelfPackPage, "Ico4"));

    FriendPackPage = FindMgmArea(Package, "A_BackPackFriend");
    FriendPackPage->SetVisible(0, 1);
    FriendPackText[0] = GetTextContent(FindMgmChild(FriendPackPage, "friend1"));
    FriendPackText[1] = GetTextContent(FindMgmChild(FriendPackPage, "friend2"));
    FriendPackText[2] = GetTextContent(FindMgmChild(FriendPackPage, "friend3"));
    FriendPackText[3] = GetTextContent(FindMgmChild(FriendPackPage, "friend4"));
    FriendPackLabels[0] = "0";
    FriendPackLabels[1] = "0";
    FriendPackLabels[2] = "0";
    FriendPackLabels[3] = "0";
    FriendPackIcons[0] = GetImageContent(FindMgmChild(FriendPackPage, "Ico1"));
    FriendPackIcons[1] = GetImageContent(FindMgmChild(FriendPackPage, "Ico2"));
    FriendPackIcons[2] = GetImageContent(FindMgmChild(FriendPackPage, "Ico3"));
    FriendPackIcons[3] = GetImageContent(FindMgmChild(FriendPackPage, "Ico4"));

    SecondFriendPackPage = FindMgmArea(Package, "A_BackPackFriend1");
    SecondFriendPackPage->SetVisible(0, 1);
    SecondFriendPackText[0] = GetTextContent(FindMgmChild(SecondFriendPackPage, "friend1"));
    SecondFriendPackText[1] = GetTextContent(FindMgmChild(SecondFriendPackPage, "friend2"));
    SecondFriendPackText[2] = GetTextContent(FindMgmChild(SecondFriendPackPage, "friend3"));
    SecondFriendPackText[3] = GetTextContent(FindMgmChild(SecondFriendPackPage, "friend4"));
    SecondFriendPackLabels[0] = "0";
    SecondFriendPackLabels[1] = "0";
    SecondFriendPackLabels[2] = "0";
    SecondFriendPackLabels[3] = "0";
    SecondFriendPackIcons[0] = GetImageContent(FindMgmChild(SecondFriendPackPage, "Ico1"));
    SecondFriendPackIcons[1] = GetImageContent(FindMgmChild(SecondFriendPackPage, "Ico2"));
    SecondFriendPackIcons[2] = GetImageContent(FindMgmChild(SecondFriendPackPage, "Ico3"));
    SecondFriendPackIcons[3] = GetImageContent(FindMgmChild(SecondFriendPackPage, "Ico4"));

    if (GetMgmPersistentData()->PlayerProfile) {
        MgmPackage *OptionsPackage = FindMgmPackage(GMgmMenuSystem->Packages, "Options");
        for (INT Slot = 0; Slot < 4; ++Slot) {
            TCHAR Name[200];
            appStrcpy(Name, *GetMgmPersistentData()->PlayerProfile->eventGetIcoGadgetInCurrentTeam(Slot, Controller));
            if (appStricmp(Name, L"") != 0)
                SelfPackIcons[Slot]->SetMaterial(OptionsPackage->FindMaterial(MgmNameId(appToAnsi(Name, 0))));
        }
    }

    Speak = FindMgmArea(Package, "A_SpeakDEF");
    SpeakText = static_cast<MgmText *>(FindMgmChild(Speak, "_TextSpeakDEF")->Content);
    HideChild(FindMgmChild(Speak, "Element1"));
    HideChild(FindMgmChild(Speak, "Element2"));
    HideChild(FindMgmChild(Speak, "Element3"));
    HideChild(FindMgmChild(Speak, "Element4"));

    Droplets = FindMgmArea(Package, "A_gouttelettes");
    Droplets->SetVisible(0, 1);
    StickShock2 = FindMgmArea(Package, "A_StickShock2");
    StickShock = FindMgmArea(Package, "A_StickShock");
    StickShock->SetVisible(0, 1);
    Extinguisher = FindMgmArea(Package, "A_Extincteur_frame");
    Extinguisher->SetVisible(0, 1);
    Extinguisher->SetPlaying(0);
    MoveMerc = FindMgmArea(Package, "Move_Merc");
    Flash = FindMgmArea(Package, "A_Flash");
    Flash->SetVisible(0, 1);
    BinocularPage = 0;
    CameraNetworkPage = 0;
    InteractionPage = 0;
    SpectatorPage = 0;
    MgmPlayerHud::InitResources();
}

// MercHud::UpdateShutdown
bool MercHud::UpdateShutdown()
{
    if (Hud->bShutDown) {
        if (!ShutdownActive) {
            ShutdownStart = INT(Controller->XLevel->TimeSeconds);
            ShutdownActive = 1;
            for (INT i = 0; i < Page->NumChildren(); ++i) {
                MgmArea *Area = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Link.Area;
                Area->SetFrame(10, 1);
                Area->SetPlaying(1);
            }
        }
        if (ShutdownStart + 12 < Controller->XLevel->TimeSeconds)
            Hud->bShutDown = 0;
        return true;
    }
    if (ShutdownActive) {
        for (INT i = 0; i < Page->NumChildren(); ++i) {
            MgmArea *Area = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Link.Area;
            if (!Area->Playing && Area->GetFrame() < 40 && Area->GetFrame() > 10) {
                Area->SetFrame(40, 1);
                Area->SetPlaying(1);
                ShutdownEnd = INT(Controller->XLevel->TimeSeconds);
            }
        }
        if (ShutdownEnd + 2 < Controller->XLevel->TimeSeconds)
            ShutdownActive = 0;
    }
    return false;
}

// MercHud::UpdatePerturbation
bool MercHud::UpdatePerturbation()
{
    if (Hud->bPerturbation) {
        if (!PerturbationActive) {
            PerturbationActive = 1;
            for (INT i = 0; i < Page->NumChildren(); ++i) {
                MgmArea *Area = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Link.Area;
                Area->SetFrame(60, 1);
                Area->SetPlaying(1);
            }
            PlaySound(Hud->Snd_HudPerturbation);
        }
        if (Hud->HudPerturbationLength + Hud->TimetobeginPerturb < Controller->Level->TimeSeconds)
            Hud->eventStopHudPerturbation();
        return true;
    }
    if (PerturbationActive) {
        PerturbationActive = 0;
        for (INT i = 0; i < Page->NumChildren(); ++i) {
            MgmArea *Area = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Link.Area;
            Area->SetFrame(0, 1);
            Area->SetPlaying(0);
        }
        if (Controller->XLevel->Engine->Audio)
            Controller->XLevel->Engine->Audio->StopSound(0, Hud->Snd_HudPerturbation);
    }
    return false;
}

// The link reads the functions below as context. Other sources record them.

