#include "versus_build.h"
#include "versus_stats_arrays.h"
#include "versus_merc_hud.h"
#include "versus_pawn_action_events.h"
#include "versus_hud_objective_types.h"
#include "versus_persistent_data.h"
#include "versus_mgm_hud_context.h"
#include "versus_player_profile.h"

TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Source);
INT appStricmp(const TCHAR *Left, const TCHAR *Right);
ANSICHAR *appToAnsi(const TCHAR *Source, ANSICHAR *Destination);

static inline MgmContent *GetContent(MgmChild *Child)
{
    return Child->Content;
}

static inline MgmImageContent *GetImageContent(MgmChild *Child)
{
    return static_cast<MgmImageContent *>(GetContent(Child));
}

static inline MgmTextContent *GetTextContent(MgmChild *Child)
{
    return static_cast<MgmTextContent *>(GetContent(Child));
}

static inline void HideChild(MgmChild *Child)
{
    Child->Visible = 0;
}

void MercHud::InitResources()
{
    if (Controller)
        Pawn = Controller->Pawn;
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
    ReticuleMessageText->SetExternalText((TCHAR *)*ReticuleMessage);
    ReticuleMessageKeyframe = GetContent(ReticuleMessageChild)->GetKeyframe();
    MessageAlert = FindMgmArea(Package, "A_MessageAlert");

    InteractionMine = FindMgmArea(Package, "A_InteractionMine");
    MineButtonImage = static_cast<MgmImage *>(GetContent(FindMgmChild(InteractionMine, "PC_Button"))->GetKeyframe());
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

    Backpack[0].Page = FindMgmArea(Package, "A_BackPackSelf");
    Backpack[0].Page->SetVisible(0, 1);
    Backpack[0].Text[0] = GetTextContent(FindMgmChild(Backpack[0].Page, "self1"));
    Backpack[0].Text[1] = GetTextContent(FindMgmChild(Backpack[0].Page, "self2"));
    Backpack[0].Text[2] = GetTextContent(FindMgmChild(Backpack[0].Page, "self3"));
    Backpack[0].Text[3] = GetTextContent(FindMgmChild(Backpack[0].Page, "self4"));
    Backpack[0].Labels[0] = "0";
    Backpack[0].Labels[1] = "0";
    Backpack[0].Labels[2] = "0";
    Backpack[0].Labels[3] = "0";
    Backpack[0].Icons[0] = GetImageContent(FindMgmChild(Backpack[0].Page, "Ico1"));
    Backpack[0].Icons[1] = GetImageContent(FindMgmChild(Backpack[0].Page, "Ico2"));
    Backpack[0].Icons[2] = GetImageContent(FindMgmChild(Backpack[0].Page, "Ico3"));
    Backpack[0].Icons[3] = GetImageContent(FindMgmChild(Backpack[0].Page, "Ico4"));

    Backpack[1].Page = FindMgmArea(Package, "A_BackPackFriend");
    Backpack[1].Page->SetVisible(0, 1);
    Backpack[1].Text[0] = GetTextContent(FindMgmChild(Backpack[1].Page, "friend1"));
    Backpack[1].Text[1] = GetTextContent(FindMgmChild(Backpack[1].Page, "friend2"));
    Backpack[1].Text[2] = GetTextContent(FindMgmChild(Backpack[1].Page, "friend3"));
    Backpack[1].Text[3] = GetTextContent(FindMgmChild(Backpack[1].Page, "friend4"));
    Backpack[1].Labels[0] = "0";
    Backpack[1].Labels[1] = "0";
    Backpack[1].Labels[2] = "0";
    Backpack[1].Labels[3] = "0";
    Backpack[1].Icons[0] = GetImageContent(FindMgmChild(Backpack[1].Page, "Ico1"));
    Backpack[1].Icons[1] = GetImageContent(FindMgmChild(Backpack[1].Page, "Ico2"));
    Backpack[1].Icons[2] = GetImageContent(FindMgmChild(Backpack[1].Page, "Ico3"));
    Backpack[1].Icons[3] = GetImageContent(FindMgmChild(Backpack[1].Page, "Ico4"));

    Backpack[2].Page = FindMgmArea(Package, "A_BackPackFriend1");
    Backpack[2].Page->SetVisible(0, 1);
    Backpack[2].Text[0] = GetTextContent(FindMgmChild(Backpack[2].Page, "friend1"));
    Backpack[2].Text[1] = GetTextContent(FindMgmChild(Backpack[2].Page, "friend2"));
    Backpack[2].Text[2] = GetTextContent(FindMgmChild(Backpack[2].Page, "friend3"));
    Backpack[2].Text[3] = GetTextContent(FindMgmChild(Backpack[2].Page, "friend4"));
    Backpack[2].Labels[0] = "0";
    Backpack[2].Labels[1] = "0";
    Backpack[2].Labels[2] = "0";
    Backpack[2].Labels[3] = "0";
    Backpack[2].Icons[0] = GetImageContent(FindMgmChild(Backpack[2].Page, "Ico1"));
    Backpack[2].Icons[1] = GetImageContent(FindMgmChild(Backpack[2].Page, "Ico2"));
    Backpack[2].Icons[2] = GetImageContent(FindMgmChild(Backpack[2].Page, "Ico3"));
    Backpack[2].Icons[3] = GetImageContent(FindMgmChild(Backpack[2].Page, "Ico4"));

    if (GetMgmPersistentData()->PlayerProfile) {
        MgmPackage *OptionsPackage = FindMgmPackage(&GMgmMenuSystem->Packages, "Options");
        for (INT Slot = 0; Slot < 4; ++Slot) {
            TCHAR Name[200];
            appStrcpy(Name, *GetMgmPersistentData()->PlayerProfile->eventGetIcoGadgetInCurrentTeam(Slot, Controller));
            if (appStricmp(Name, L"") != 0)
                Backpack[0].Icons[Slot]->SetMaterial(OptionsPackage->FindMaterial(MgmNameId(appToAnsi(Name, 0))));
        }
    }

    Speak = FindMgmArea(Package, "A_SpeakDEF");
    SpeakText = FindMgmChild(Speak, "_TextSpeakDEF")->Content;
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
    HudState = 0;
    InteractionPage = 0;
    SpectatorPage = 0;
    MgmPlayerHud::InitResources();
}
