// mission_manager_methods.cpp -- UEMissionManager: script natives for objectives and statistics
#include "../../script/script_frame.h"
#include "../../actor/actor.h"
#include "../../actor/controllers.h"
#include "../../actor/pawns.h"
#include "../../core/app_text.h"
#include "../../core/config_cache.h"
#include "../../engine/map_names.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../../sound/sound.h"
#include "../pawn/echelon_pawn.h"
#include "../hud/map_system.h"
#include "../objects/main_gun.h"
#include "../objects/weapon.h"
#include "../player/echelon_player_controller.h"
#include "echelon_level_info.h"
#include "global_mission_manager.h"
#include "inventory.h"
#include "mission_manager.h"

// UEMissionManager::SetupPlayer: gives the weapons of a player their parts and their ammunition.
// The C++ block of the script class declares it.
void UEMissionManager::SetupPlayer(AEPlayerController *epc)
{
    if (!epc)
        return;
    AEMainGun *Gun = (AEMainGun *)epc->MainGun;
    if (Gun) {
        Gun->DestroyAttachment(1, 1, 1, 1);
        Gun->CreateAttachment(AttachForegrip, AttachLauncher, AttachSniper, AttachShotgun);
        if (m_eLoadoutType != ELOADOUTTYPE_HOST_ELITE
                && m_eLoadoutType != ELOADOUTTYPE_CLIENT_ELITE) {
            Gun->DefaultAmmo(BU_Standard);
            Gun->AddAmmo(BU_Standard, AmmoClipSC20k);
        } else {
            Gun->AmmoPool.ClipAmmo = 0;
            Gun->AmmoPool.TotalAmmo = 0;
        }
        if (AttachShotgun)
            Gun->AddAmmo(BU_Shotgun, AmmoClipShotgun);
        if (AttachSniper)
            Gun->AddAmmo(BU_Sniper, AmmoClipSniper);
        UBOOL bSwitch = 0;
        switch (StartupAttach) {
        case EAttachType_Standard:
            bSwitch = Gun->ForeGrip && Gun->ActiveMode != 0;
            break;
        case EAttachType_Launcher:
            bSwitch = Gun->Launcher && Gun->ActiveMode != 1;
            break;
        case EAttachType_Sniper:
            bSwitch = Gun->Sniper && Gun->ActiveMode != 2;
            break;
        case EAttachType_Shotgun:
            bSwitch = Gun->ShotGun && Gun->ActiveMode != 3;
            break;
        }
        if (bSwitch)
            Gun->SwitchAttachment();
        Gun->SetStock(0);
    }
    if (epc->HandGun) {
        if (m_eLoadoutType != ELOADOUTTYPE_HOST_ELITE
                && m_eLoadoutType != ELOADOUTTYPE_CLIENT_ELITE) {
            epc->HandGun->DefaultAmmo(BU_Standard);
            epc->HandGun->AddAmmo(BU_Standard, AmmoClip57);
        } else {
            epc->HandGun->AmmoPool.ClipAmmo = 0;
            epc->HandGun->AmmoPool.TotalAmmo = 0;
        }
    }
}

// UEMissionManager::ApplyCurrentEquipments: puts what the mission gives into the inventory of the
// player. The C++ block of the script class declares it.
UBOOL UEMissionManager::ApplyCurrentEquipments()
{
    if (!m_EPC || !m_EPC->EPawn || !m_EPC->EPawn->FullInventory)
        return 0;
    eventInitInventory(m_EPC->EPawn, 1);
    INT NumPermanent = 0;
    for (INT i = 0; i < m_EPC->EPawn->DynInitialInventory.Num(); i++) {
        if (!m_EPC->EPawn->DynInitialInventory(i))
            continue;
        AEInventoryItem *Item = (AEInventoryItem *)m_EPC->GetLevel()->SpawnActor(
            m_EPC->EPawn->DynInitialInventory(i), NAME_None, m_EPC->EPawn->Location,
                m_EPC->EPawn->Rotation, 0, 0, 0,
            m_EPC, m_EPC->EPawn);
        if (!Item)
            continue;
        if (Item->Category == CAT_PERMANENT)
            NumPermanent++;
        UBOOL bFull = 0;
        if (!m_EPC->EPawn->FullInventory->GetItemByClass(
                m_EPC->EPawn->DynInitialInventory(i)->GetFName()) &&
            m_iInventoryLimitation != -1 &&
            m_EPC->EPawn->FullInventory->InventoryList.Num() - NumPermanent >=
                m_iInventoryLimitation) {
            bFull = 1;
        } else if (m_EPC->EPawn->FullInventory->CanAddItem(Item)) {
            Item->SetOwner(m_EPC);
            Item->Controller = m_EPC;
            m_EPC->EPawn->FullInventory->AddInventoryItem(Item);
            continue;
        }
        m_EPC->GetLevel()->DestroyActor(Item);
        if (bFull)
            break;
    }
    SetupPlayer(m_EPC);
    return 1;
}

// UEMissionManager::ObjectiveRemove: ends an objective. The C++ block of the script class declares
// it.
void UEMissionManager::ObjectiveRemove(const FString &id, const ePSObjectiveStatus &Status)
{
    for (INT i = 0; i < Objectives.Num(); i++) {
        FsPSObjective &Objective = Objectives(i);
        if (Objective.ID == id) {
            if (m_EPC) {
                m_bObjectivesChanged = 1;
                m_EPC->VirtualSlot184(11, 0, 0);
            }
            Objective.ObjectiveStatus = Status;
            AEchelonLevelInfo *Info = (AEchelonLevelInfo *)m_EPC->GetLevel()->Actors(0);
            if (Info && Info->Mini3DMapSystem)
                Info->Mini3DMapSystem->NotifyToggleObj(id, 0);
            if (pGMM)
                pGMM->ObjectiveRemove(m_EPC, Objective);
            return;
        }
    }
}

// UEMissionManager::LoadEquipmentsSetup: reads the equipment of the loadout from a configuration
// file. The C++ block of the script class declares it.
UBOOL UEMissionManager::LoadEquipmentsSetup(const TCHAR *szFile)
{
    FString Section;
    switch (m_eLoadoutType) {
    case ELOADOUTTYPE_STEALTH:
        Section = L"LOADOUT_STEALTH";
        break;
    case ELOADOUTTYPE_ASSAULT:
        Section = L"LOADOUT_ASSAULT";
        break;
    case ELOADOUTTYPE_HOST:
        Section = L"LOADOUT_HOST";
        break;
    case ELOADOUTTYPE_CLIENT:
        Section = L"LOADOUT_CLIENT";
        break;
    case ELOADOUTTYPE_HOST_ELITE:
        Section = L"LOADOUT_HOST_ELITE";
        break;
    case ELOADOUTTYPE_CLIENT_ELITE:
        Section = L"LOADOUT_CLIENT_ELITE";
        break;
    }
    if (Section == L"") {
        LoadConfig(0, 0, szFile);
    } else {
        const TCHAR *Attach = GConfig->GetStr(*Section, L"StartupAttach", szFile);
        if (!appStricmp(Attach, L"EAttachType_Standard"))
            StartupAttach = EAttachType_Standard;
        if (!appStricmp(Attach, L"EAttachType_Launcher"))
            StartupAttach = EAttachType_Launcher;
        if (!appStricmp(Attach, L"EAttachType_Sniper"))
            StartupAttach = EAttachType_Sniper;
        if (!appStricmp(Attach, L"EAttachType_Shotgun"))
            StartupAttach = EAttachType_Shotgun;
        GConfig->GetInt(*Section, L"AttachForegrip", AttachForegrip, szFile);
        GConfig->GetInt(*Section, L"AttachLauncher", AttachLauncher, szFile);
        GConfig->GetInt(*Section, L"AttachSniper", AttachSniper, szFile);
        GConfig->GetInt(*Section, L"AttachShotgun", AttachShotgun, szFile);
        GConfig->GetInt(*Section, L"AmmoClipSC20k", AmmoClipSC20k, szFile);
        GConfig->GetInt(*Section, L"AmmoClip57", AmmoClip57, szFile);
        GConfig->GetInt(*Section, L"AmmoClipShotgun", AmmoClipShotgun, szFile);
        GConfig->GetInt(*Section, L"AmmoClipSniper", AmmoClipSniper, szFile);
        GConfig->GetInt(*Section, L"StickyCamera", StickyCamera, szFile);
        GConfig->GetInt(*Section, L"StickyShocker", StickyShocker, szFile);
        GConfig->GetInt(*Section, L"GazGrenade", GazGrenade, szFile);
        GConfig->GetInt(*Section, L"RingAirfoilRound", RingAirfoilRound, szFile);
        GConfig->GetInt(*Section, L"FragGrenade", FragGrenade, szFile);
        GConfig->GetInt(*Section, L"FlashGrenade", FlashGrenade, szFile);
        GConfig->GetInt(*Section, L"SmokeGrenade", SmokeGrenade, szFile);
        GConfig->GetInt(*Section, L"WallMine", WallMine, szFile);
    }
    return 1;
}

// UEMissionManager::execObjectiveRemove: script native. Ends an objective.
void UEMissionManager::execObjectiveRemove(FFrame &Stack, void *const Result)
{
    P_GET_STR(ID);
    P_GET_BYTE(Status);
    P_FINISH;

    ObjectiveRemove(ID, (ePSObjectiveStatus)Status);
}

// UEMissionManager::execAddStats: script native. Counts something that happened.
void UEMissionManager::execAddStats(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(Action);
    P_GET_OBJECT(AActor, reference);
    P_FINISH;

    AddStats((eMMStatAction)Action, reference);
}

// UEMissionManager::execObjectiveAdd: script native. Adds an objective.
void UEMissionManager::execObjectiveAdd(FFrame &Stack, void *const Result)
{
    P_GET_STR(Package);
    P_GET_STR(section);
    P_GET_STR(Key);
    P_GET_STR(ID);
    P_GET_BYTE(Type);
    P_GET_INT(ratingpt);
    P_GET_BYTE(rule);
    P_GET_FLOAT(TimeLimit);
    P_GET_INT(ObjectivePriority);
    FString detailkey(L"");
    Stack.Step(Stack.Object, &detailkey);
    P_FINISH;

    ObjectiveAdd(Package, section, Key, ID, (ePSObjectiveType)Type, ratingpt,
        (ePSObjectiveRule)rule, TimeLimit,
                 ObjectivePriority, detailkey);
}

// UEMissionManager::execRetrieveEquipmentSetup: script native. Finds the equipment of a map.
void UEMissionManager::execRetrieveEquipmentSetup(FFrame &Stack, void *const Result)
{
    P_GET_STR(szMapName);
    P_FINISH;

    RetrieveEquipmentSetup(szMapName, (ELOADOUTTYPE)m_eLoadoutType);
}

// UEMissionManager::AddStats: counts something that happened. The C++ block of the script class
// declares it.
void UEMissionManager::AddStats(eMMStatAction action, AActor *reference)
{
    UBOOL bHandled = 0;
    if (reference) {
        if (reference->bIsPawn && ((AEPawn *)reference)->bNotInStats &&
            (action == STAT_EnemyKilled || action == STAT_CivilianKilled))
            bHandled = 1;
        else if (action == STAT_EnemyKilled || action == STAT_CivilianKilled) {
            for (INT i = 0; i < MissionStats.Num(); i++) {
                if (MissionStats(i).ReferenceData == reference &&
                    (MissionStats(i).m_statActionType == STAT_EnemyKnocked ||
                     MissionStats(i).m_statActionType == STAT_CivilianKnocked)) {
                    MissionStats.Remove(i);
                    break;
                }
            }
        }
    }
    if (bHandled)
        return;
    for (INT j = 0; j < MissionStats.Num(); j++) {
        FsMMStatAction &Stat = MissionStats(j);
        if (reference && Stat.ReferenceData == reference) {
            if (Stat.m_statActionType == action) {
                bHandled = 1;
                break;
            }
            if ((Stat.m_statActionType == STAT_EnemyInjured
                    || Stat.m_statActionType == STAT_CivilianInjured) &&
                (action == STAT_EnemyKilled || action == STAT_CivilianKilled)) {
                Stat.m_statActionType = action;
                bHandled = 1;
                break;
            }
        }
    }
    if (bHandled)
        return;
    FsMMStatAction &NewStat = MissionStats(MissionStats.AddZeroed());
    NewStat.m_statActionType = action;
    NewStat.ReferenceData = reference;
}

// UEMissionManager::AddNote: writes a text into the notes of the player. The C++ block of the
// script class declares it.
void UEMissionManager::AddNote(const FString &note)
{
    UBOOL bKnown = 0;
    for (INT i = 0; i < Notes.Num(); i++) {
        if (Notes(i).Note == note) {
            bKnown = 1;
            break;
        }
    }
    if (bKnown)
        return;
    m_bNotesChanged = 1;
    m_EPC->VirtualSlot184(13, 0, 0);
    FstNoteInfo &Info = Notes(Notes.AddZeroed());
    Info.Note = note;
    if (pGMM)
        pGMM->AddNote(m_EPC, Info);
}

// UEMissionManager::AddDocument: remembers a mail, a sound or an image that the player found. The
// C++ block of the script class declares it.
void UEMissionManager::AddDocument(EDOCUMENTTYPE eDocType, const UObject *pContent,
    const FString &from,
    const FString &file)
{
    UBOOL bKnown = 0;
    for (INT i = 0; i < m_arrDocuments.Num(); i++) {
        FSDOCUMENT &Known = m_arrDocuments(i);
        if (eDocType == EDOCTYPEEMAIL)
            bKnown = Known.m_szFrom == from && Known.m_szFile == file;
        else
            bKnown = Known.m_objContent == pContent;
        if (bKnown)
            break;
    }
    if (bKnown)
        return;
    FSDOCUMENT &Document = m_arrDocuments(m_arrDocuments.AddZeroed());
    Document.m_eDocType = eDocType;
    Document.m_objContent = (UObject *)pContent;
    Document.m_szLocation = RemoveMapExtension(m_EPC->GetLevel()->URL.Map);
    Document.m_szFrom = from;
    Document.m_szFile = file;
    if (pGMM)
        pGMM->AddDocument(m_EPC, Document);
}

// UEMissionManager::ObjectiveAdd: adds an objective. The C++ block of the script class declares it.
void UEMissionManager::ObjectiveAdd(const FString &package, const FString &section,
    const FString &key,
    const FString &id, const ePSObjectiveType &type, const INT &ratingpt,
        const ePSObjectiveRule &rule,
    const FLOAT &TimeLimit, const INT &ObjectivePriority, const FString &detailkey)
{
    UBOOL bKnown = 0;
    for (INT i = 0; i < Objectives.Num(); i++) {
        if (Objectives(i).ID == id) {
            bKnown = 1;
            break;
        }
    }
    if (bKnown)
        return;
    FsPSObjective &Objective = Objectives(Objectives.AddZeroed());
    Objective.Package = package;
    Objective.section = section;
    Objective.Key = key;
    Objective.ID = id;
    Objective.ObjectiveType = type;
    Objective.ObjectiveRatingPt = ratingpt;
    Objective.ObjectiveStatus = PSOS_NotCompleted;
    Objective.ObjectiveRule = rule;
    Objective.TimeLimit = TimeLimit;
    Objective.ObjectivePriority = ObjectivePriority;
    Objective.detailkey = detailkey;
    if (m_EPC) {
        m_bObjectivesChanged = 1;
        m_EPC->VirtualSlot184(11, 0, 0);
    }
    AEchelonLevelInfo *Info = (AEchelonLevelInfo *)m_EPC->GetLevel()->Actors(0);
    if (Info && Info->Mini3DMapSystem)
        Info->Mini3DMapSystem->NotifyToggleObj(id, 1);
    if (pGMM)
        pGMM->ObjectiveAdd(m_EPC, Objective);
}

// UEMissionManager::AddCommunication: queues a message for the player. The C++ block of the script
// class declares it.
void UEMissionManager::AddCommunication(AActor *pOwner, eTransmissionType eType,
    const TCHAR *szText,
    USound *pSound, eSpecialEvent eEvent, const TCHAR *szSpecialText)
{
    FeCOMMUNICATION &Message = m_arrCommunications(m_arrCommunications.AddZeroed());
    Message.m_eType = eType;
    Message.m_szSpecialEvent = eEvent;
    Message.m_szMessage = szText;
    Message.m_sndVoiceMessage = pSound;
    Message.m_szSpecialMessage = szSpecialText;
    Message.m_pOwner = pOwner;
    Message.m_fDuration = 5.0f;
    Message.m_fTimeElapsed = 0;
    if (Message.m_sndVoiceMessage)
        Message.m_fDuration = Message.m_sndVoiceMessage->GetDuration();
    if (m_EPC)
        m_EPC->VirtualSlot184(24, 0, 0);
}

// UEMissionManager::ReloadEquipments: takes the equipment away and gives that of a named loadout.
// The C++ block of the script class declares it.
UBOOL UEMissionManager::ReloadEquipments(const TCHAR *szType)
{
    if (!m_EPC || !m_EPC->EPawn)
        return 0;
    ELOADOUTTYPE Type = ELOADOUTTYPE_DEFAULT;
    if (szType) {
        if (!appStricmp(szType, L"REDDING"))
            Type = ELOADOUTTYPE_DEFAULT;
        else if (!appStricmp(szType, L"STEALTH"))
            Type = ELOADOUTTYPE_STEALTH;
        else if (!appStricmp(szType, L"ASSAULT"))
            Type = ELOADOUTTYPE_ASSAULT;
        else if (!appStricmp(szType, L"HOST"))
            Type = ELOADOUTTYPE_HOST;
        else if (!appStricmp(szType, L"CLIENT"))
            Type = ELOADOUTTYPE_CLIENT;
        else if (!appStricmp(szType, L"HOSTELITE"))
            Type = ELOADOUTTYPE_HOST_ELITE;
        else if (!appStricmp(szType, L"CLIENTELITE"))
            Type = ELOADOUTTYPE_CLIENT_ELITE;
    }
    FString MapName = RemoveMapExtension(m_EPC->GetLevel()->URL.Map);
    ClearCurrentEquipments();
    GiveEquipments(MapName, Type);
    return ApplyCurrentEquipments();
}

// UEMissionManager::ClearCurrentEquipments: takes the equipment back. What the level start gave
// stays.
UBOOL UEMissionManager::ClearCurrentEquipments()
{
    if (!m_EPC || !m_EPC->EPawn)
        return 0;
    StartupAttach = 0;
    AttachLauncher = 0;
    AttachForegrip = 0;
    AttachSniper = 0;
    AttachShotgun = 0;
    AmmoClipSC20k = 0;
    AmmoClip57 = 0;
    AmmoClipShotgun = 0;
    AmmoClipSniper = 0;
    StickyCamera = 0;
    StickyShocker = 0;
    GazGrenade = 0;
    RingAirfoilRound = 0;
    FragGrenade = 0;
    FlashGrenade = 0;
    SmokeGrenade = 0;
    WallMine = 0;
    m_EPC->EPawn->DynInitialInventory.Empty();
    AEPawn *Default = (AEPawn *)m_EPC->EPawn->GetClass()->Defaults.Data;
    if (Default) {
        for (INT i = 0; i < Default->DynInitialInventory.Num(); i++)
            m_EPC->EPawn->DynInitialInventory.AddItem(Default->DynInitialInventory(i));
    }
    TArray<AEInventoryItem *> Destroyed;
    TArray<AEInventoryItem *> Removed;
    if (Default) {
        for (INT i = 0; i < m_EPC->EPawn->FullInventory->InventoryList.Num(); i++) {
            FInvItemInfo *Info = &m_EPC->EPawn->FullInventory->InventoryList(i);
            if (!Info || Info->Items.Num() <= 0)
                continue;
            AEInventoryItem *Item = Info->Items.Last();
            for (INT j = 0; j < m_EPC->EPawn->DynInitialInventory.Num(); j++) {
                if (!Item)
                    break;
                if (m_EPC->EPawn->FullInventory->GetItemByClass(
                        m_EPC->EPawn->DynInitialInventory(j)->GetFName()) == Item) {
                    AEWeapon *Weapon = Cast<AEWeapon>(Item);
                    if (Weapon) {
                        Weapon->DefaultAmmo((eBulletType)0);
                        AEMainGun *Gun = Cast<AEMainGun>(Weapon);
                        if (Gun)
                            Gun->DestroyAttachment(1, 1, 1, 1);
                    }
                    Item = 0;
                }
            }
            if (Item && Info) {
                Destroyed += Info->Items;
                if (Item)
                    Removed.AddItem(Item);
            }
        }
    }
    for (INT i = 0; i < Removed.Num(); i++)
        m_EPC->EPawn->FullInventory->RemoveItem(Removed(i), 1, 1);
    for (INT i = 0; i < Destroyed.Num(); i++)
        m_EPC->GetLevel()->DestroyActor(Destroyed(i));
    return 1;
}
