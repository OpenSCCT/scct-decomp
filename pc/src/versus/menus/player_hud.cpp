// player_hud.cpp -- construction and destruction of the spy and mercenary HUD pages
#include "../build.h"
#include "../core/containers.h"
#include "player_hud_classes.h"
#include "../core/arrays.h"
#include "mgm_bindings.h"
#include "mgm_hud_context.h"
#include "../game/pawn/pawn_action_events.h"
#include "../actor/game_replication_info.h"
#include "../core/registration_arrays.h"
#include "../core/array_growth.inl"
#include "../render/scene_level_types.h"
#include "../game/hud/hud_objective_types.h"

INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// GetMgmImage
static inline MgmImageKeyframe *GetMgmImage(MgmChild *Child)
{
    return static_cast<MgmImage *>(Child->Content)->GetKeyframe();
}

// MercHud::CloseScreen
void MercHud::CloseScreen()
{
    MgmPlayerHud::CloseScreen();
}

// SpyHud::CloseScreen
void SpyHud::CloseScreen()
{
    MgmPlayerHud::CloseScreen();
}

// MercHud::MercHud
MercHud::MercHud() : MgmPlayerHud("Hud", "P_HudDEF")
{
}

// SpyHud::SpyHud
SpyHud::SpyHud() : MgmPlayerHud("Hud", "P_HudATT")
{
}

// MgmPlayerHud::UpdateTutorialMessage
void MgmPlayerHud::UpdateTutorialMessage()
{
    if (Hud->sTutoMap.Len() >= 4 &&
        GetMgmPlayerController()->GetLevel()->GetLevelInfo()->NetMode == NM_Standalone) {
        // The x86 variadic call passes the FString by value. Its first word supplies the %s buffer.
        appSprintf(TutorialLabel, L"%s", Hud->sTutoMap);
        if (!TutorialMessage->Visible) {
            TutorialMessage->SetVisible(1, 1);
            TutorialMessage->SetTime(0, 1);
            TutorialMessage->SetPlaying(1);
        }
    } else {
        appSprintf(TutorialLabel, L"");
        if (TutorialMessage->Visible)
            TutorialMessage->SetVisible(0, 1);
    }
    TutorialMessageText->SetText(TutorialLabel);
}

// MgmPlayerHud::InitResources
void MgmPlayerHud::InitResources()
{
    Page->SetVisible(0, 1);
    Active = 1;
    ClockActive = 0;

    Gauge = FindMgmArea(Package, "A_Jauge");
    GaugeBar = &GetMgmImage(FindMgmChild(Gauge, "jaugeinterne"))->Region;
    GaugeLeft = &GetMgmImage(FindMgmChild(Gauge, "jaugeindicator_gauche"))->Region;
    GaugeRight = &GetMgmImage(FindMgmChild(Gauge, "jaugeindicator_droite"))->Region;
    PoisonGauge = FindMgmArea(Package, "jauge_poison");
    PoisonGauge->SetVisible(0, 1);
    GaugeHeight = 133.0f;
    ReferenceGaugeValue = 100.0f;
    GaugeSample = 0;

    Gadget = FindMgmArea(Package, "A_Gadget");
    Gadget->SetVisible(0, 1);
    GadgetIcon = static_cast<MgmImage *>(FindMgmChild(Gadget, "Gadget")->Content);
    GadgetName = static_cast<MgmText *>(FindMgmChild(Gadget, "NomGadget")->Content);
    GadgetNumber = static_cast<MgmText *>(FindMgmChild(Gadget, "NbGadget")->Content);

    Clock = FindMgmArea(Package, "A_Chrono");
    ClockText = static_cast<MgmText *>(FindMgmChild(Clock, "Chrono")->Content);
    if (Controller->GameReplicationInfo->GameMode == GM_DeathMatch) {
        FindMgmArea(Package, "A_Objectif")->SetVisible(0, 1);
        Objective = FindMgmArea(Package, "A_deathmatch");
        ObjectiveText = static_cast<MgmText *>(FindMgmChild(Objective, "objectif")->Content);
    } else {
        FindMgmArea(Package, "A_deathmatch")->SetVisible(0, 1);
        Objective = FindMgmArea(Package, "A_Objectif");
        ObjectiveText = static_cast<MgmText *>(FindMgmChild(Objective, "objectif")->Content);
    }

    HackTimer = FindMgmArea(Package, "A_ChronoHack");
    HackTimer->SetVisible(0, 1);
    HackTime = static_cast<MgmText *>(FindMgmChild(HackTimer, "Chrono_Hack")->Content);
    ObjectiveTimers[0] = FindMgmArea(Package, "A_ChronoObjectif");
    ObjectiveTimers[0]->SetVisible(0, 1);
    ObjectiveTimes[0] = static_cast<MgmText *>(FindMgmChild(ObjectiveTimers[0], "Chrono_Objectif")->Content);
    ObjectiveTimers[1] = FindMgmArea(Package, "A_ChronoObjectif2");
    ObjectiveTimers[1]->SetVisible(0, 1);
    ObjectiveTimes[1] = static_cast<MgmText *>(FindMgmChild(ObjectiveTimers[1], "Chrono_Objectif2")->Content);
    AlarmTimer = FindMgmArea(Package, "A_ChronoAlarme");
    AlarmTimer->SetVisible(0, 1);
    AlarmTime = static_cast<MgmText *>(FindMgmChild(AlarmTimer, "Chrono_Alarm")->Content);

    Options = FindMgmPackage(GMgmMenuSystem->Packages, "Options");
    Ballistic = FindMgmArea(Package, "A_Ballistic");
    BallisticState = 0;
    Ballistic->SetVisible(0, 1);

    BindMgmArea(Radar, Package, "A_Radar");
    BindMgmArea(CompassBackground, Package, "FondBoussole");
    TArray<MgmChild *> &RadarTeammates = Teammates;
    RadarTeammates.ArrayNum = 0;
    TArray<MgmChild *> &RadarTeammatesHigher = TeammatesHigher;
    RadarTeammatesHigher.ArrayNum = 0;
    TArray<MgmChild *> &RadarTeammatesLower = TeammatesLower;
    RadarTeammatesLower.ArrayNum = 0;
    RadarTeammates.AddItem(FindMgmChild(Radar, "IconTeammate1"));
    RadarTeammatesHigher.AddItem(FindMgmChild(Radar, "IconTeammate1Higher"));
    RadarTeammatesLower.AddItem(FindMgmChild(Radar, "IconTeammate1Lower"));
    RadarTeammates.AddItem(FindMgmChild(Radar, "IconTeammate2"));
    RadarTeammatesHigher.AddItem(FindMgmChild(Radar, "IconTeammate2Higher"));
    RadarTeammatesLower.AddItem(FindMgmChild(Radar, "IconTeammate2Lower"));
    for (INT i = 0; i < 2; ++i) {
        RadarTeammates(i)->Visible = 0;
        RadarTeammatesHigher(i)->Visible = 0;
        RadarTeammatesLower(i)->Visible = 0;
    }

    RadarTeammateCount = 0;
    TArray<MgmChild *> &RadarEnemies = Enemies;
    RadarEnemies.ArrayNum = 0;
    TArray<MgmChild *> &RadarEnemiesHigher = EnemiesHigher;
    RadarEnemiesHigher.ArrayNum = 0;
    TArray<MgmChild *> &RadarEnemiesLower = EnemiesLower;
    RadarEnemiesLower.ArrayNum = 0;
    TArray<MgmChild *> &RadarEnemyArrows = EnemyArrows;
    RadarEnemyArrows.ArrayNum = 0;
    RadarEnemies.AddItem(FindMgmChild(Radar, "IconEnemy1"));
    RadarEnemiesHigher.AddItem(FindMgmChild(Radar, "IconEnemy1Higher"));
    RadarEnemiesLower.AddItem(FindMgmChild(Radar, "IconEnemy1Lower"));
    RadarEnemyArrows.AddItem(FindMgmChild(Radar, "IconEnemyArrow1"));
    RadarEnemies.AddItem(FindMgmChild(Radar, "IconEnemy2"));
    RadarEnemiesHigher.AddItem(FindMgmChild(Radar, "IconEnemy2Higher"));
    RadarEnemiesLower.AddItem(FindMgmChild(Radar, "IconEnemy2Lower"));
    RadarEnemyArrows.AddItem(FindMgmChild(Radar, "IconEnemyArrow2"));
    RadarEnemies.AddItem(FindMgmChild(Radar, "IconEnemy3"));
    RadarEnemiesHigher.AddItem(FindMgmChild(Radar, "IconEnemy3Higher"));
    RadarEnemiesLower.AddItem(FindMgmChild(Radar, "IconEnemy3Lower"));
    RadarEnemyArrows.AddItem(FindMgmChild(Radar, "IconEnemyArrow3"));
    for (INT enemy = 0; enemy < 3; ++enemy) {
        RadarEnemies(enemy)->Visible = 0;
        RadarEnemiesHigher(enemy)->Visible = 0;
        RadarEnemiesLower(enemy)->Visible = 0;
        RadarEnemyArrows(enemy)->Visible = 0;
    }

    RadarEnemyCount = 0;
    CompassImage = GetMgmImage(FindMgmChild(CompassBackground, "Fond"));
    MgmImageRegion RadarRegion = GetMgmImage(Teammates(0))->Region;
    RadarIconLeft = RadarRegion.Left;

    BindMgmArea(SystemMessage, Package, "A_MessageSystem");
    BindMgmArea(StateMessage, Package, "A_MessageState");
    BindMgmArea(GameMessage, Package, "A_MessageGame");
    BindMgmArea(TutorialMessage, Package, "A_TutoMessage");
    TutorialMessage->SetVisible(0, 1);
    TutorialMessageChild = FindMgmChild(TutorialMessage, "messageTuto");
    BindMgmArea(ZoneMessage, Package, "A_ZoneMessage");
    ZoneMessageChild = FindMgmChild(ZoneMessage, "_ZoneMessage");
    ZoneMessage->SetVisible(0, 1);
    SystemMessageText = static_cast<MgmText *>(FindMgmChild(SystemMessage, "messageSystem")->Content);
    StateMessageText = static_cast<MgmText *>(FindMgmChild(StateMessage, "messageState")->Content);
    GameMessageText = static_cast<MgmText *>(FindMgmChild(GameMessage, "messageGame")->Content);
    TutorialMessageText = static_cast<MgmText *>(TutorialMessageChild->Content);
    ZoneMessageText = static_cast<MgmText *>(ZoneMessageChild->Content);

    BindMgmArea(Heart[0], Package, "A_Heart");
    BindMgmArea(Heart[1], Package, "A_Heart1");
    Heart[0]->SetVisible(0, 1);
    Heart[1]->SetVisible(0, 1);
    BindMgmArea(RadarTrap, Package, "radar_piege");
    RadarTrap->SetVisible(0, 1);

    BindMgmArea(ConnectedPlayers, Package, "A_PCConnectedPlayers");
    PlayerChildren[0] = FindMgmChild(ConnectedPlayers, "PCTextPlayer1");
    PlayerChildren[1] = FindMgmChild(ConnectedPlayers, "PCTextPlayer2");
    PlayerChildren[2] = FindMgmChild(ConnectedPlayers, "PCTextPlayer3");
    PlayerChildren[3] = FindMgmChild(ConnectedPlayers, "PCTextPlayer4");
    ObjectiveChildren[0] = FindMgmChild(ConnectedPlayers, "PCText_ObjOrKills1");
    ObjectiveChildren[1] = FindMgmChild(ConnectedPlayers, "PCText_ObjOrKills2");
    ObjectiveChildren[2] = FindMgmChild(ConnectedPlayers, "PCText_ObjOrKills3");
    ObjectiveChildren[3] = FindMgmChild(ConnectedPlayers, "PCText_ObjOrKills4");
    LivesChildren[0] = FindMgmChild(ConnectedPlayers, "PCText_Lives1");
    LivesChildren[1] = FindMgmChild(ConnectedPlayers, "PCText_Lives2");
    LivesChildren[2] = FindMgmChild(ConnectedPlayers, "PCText_Lives3");
    LivesChildren[3] = FindMgmChild(ConnectedPlayers, "PCText_Lives4");

    for (INT j = 0; j < 4; ++j) {
        PlayerText[j] = static_cast<MgmText *>(PlayerChildren[j]->Content);
        PlayerObjectiveText[j] = static_cast<MgmText *>(ObjectiveChildren[j]->Content);
        LivesText[j] = static_cast<MgmText *>(LivesChildren[j]->Content);
        appSprintf(LivesLabels[j], L"");
        appSprintf(ObjectiveLabels[j], L"");
        PlayerObjectiveText[j]->SetText(ObjectiveLabels[j]);
        LivesText[j]->SetText(LivesLabels[j]);
    }

    SpyIcons[0] = FindMgmChild(ConnectedPlayers, "IcoSpy1");
    SpyIcons[1] = FindMgmChild(ConnectedPlayers, "IcoSpy2");
    SpyIcons[2] = FindMgmChild(ConnectedPlayers, "IcoSpy3");
    SpyIcons[3] = FindMgmChild(ConnectedPlayers, "IcoSpy4");
    MercIcons[0] = FindMgmChild(ConnectedPlayers, "IcoMerc1");
    MercIcons[1] = FindMgmChild(ConnectedPlayers, "IcoMerc2");
    MercIcons[2] = FindMgmChild(ConnectedPlayers, "IcoMerc3");
    MercIcons[3] = FindMgmChild(ConnectedPlayers, "IcoMerc4");
    SpectatorIcons[0] = FindMgmChild(ConnectedPlayers, "IcoSpectator1");
    SpectatorIcons[1] = FindMgmChild(ConnectedPlayers, "IcoSpectator2");
    SpectatorIcons[2] = FindMgmChild(ConnectedPlayers, "IcoSpectator3");
    SpectatorIcons[3] = FindMgmChild(ConnectedPlayers, "IcoSpectator4");

    FindMgmArea(Package, "A_GameInvite")->SetVisible(0, 1);
    MgmHudPage::InitResources();
}

// MgmPlayerHud::OnTick
bool MgmPlayerHud::OnTick(MgmPage *Shown, FLOAT DeltaSeconds)
{
    UpdateGauge();
    UpdateGadget();
    UpdateClock();
    UpdateObjective();
    UpdateHackTimer();
    UpdateAlarmTimer();
    UpdateRadar();
    UpdateMessages();
    UpdateBallistic();
    UpdateSpeak();
    UpdateRadarTrap();
    UpdateConnectedPlayers();

    if (Controller->GameReplicationInfo && Controller->PlayerReplicationInfo && Active) {
        Active = 0;
        for (INT i = 0; i < Page->NumChildren(); ++i) {
            MgmArea *Child = static_cast<MgmAreaContent *>(Page->Children[i]->Content)->Link.Area;
            Child->SetTime(0, 1);
            Child->SetPlaying(0);
        }
        Radar->SetPlaying(1);
        Page->SetVisible(1, 1);
    }
    UpdateTutorialMessage();
    return false;
}
