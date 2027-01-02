// load_map_views.h -- parts of classes that UGameEngine::LoadMap uses and the shared headers do not
// have yet
//
// The names of the methods and members here are invented unless a comment says where they come
// from.
#ifndef CAMPAIGN_ENGINE_LOAD_MAP_VIEWS_H
#define CAMPAIGN_ENGINE_LOAD_MAP_VIEWS_H

#include "../actor/controllers.h"
#include "../actor/level_infos.h"
#include "../actor/pawns.h"
#include "../actor/volumes.h"
#include "../core/config_cache.h"
#include "../input/input.h"
#include "../level/level.h"
#include "../menus/match_settings.h"
#include "../object/field_iterator.h"
#include "../object/object_iterator.h"
#include "../object/property.h"
#include "../object/subsystem.h"
#include "../render/render_device.h"
#include "client.h"
#include "engine.h"
#include "game_flow_screens.h"
#include "game_info_class.h"
#include "map_names.h"
#include "pc_game_options.h"
#include "viewport.h"

// VIEW: part of UAudioSubsystem, to be joined with sound/audio_subsystem.h
class UMapAudio : public USubsystem {
public:
    virtual ~UMapAudio();
    virtual void VirtualSlot25();
    virtual void SetViewport(UViewport *Viewport);  // slot 26, name taken over from Versus
    virtual void VirtualSlot27();
    virtual UBOOL StopSound(AActor *Actor, USound *Sound, FLOAT FadeTime, INT Slot);
    virtual UViewport *GetViewport();
    virtual void VirtualSlot30();
    // The names behind Slot are those of the script function Actor.PlaySound.
    virtual UBOOL PlaySound(AActor *Actor, USound *Sound, BYTE Slot, FLOAT Fade, INT FadeType,
                            FLOAT dbValue, UBOOL Mask);
    virtual UBOOL IsPlaying(AActor *Actor, USound *Sound);
    virtual UBOOL IsPlayingAnyActor(AActor *Actor);
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void ChangeSoundVolume(AActor *Actor, USound *Sound, FLOAT Volume, INT Slot);
    virtual void VirtualSlot37(AActor *Actor, INT Option2, INT Option3, FLOAT Option4, INT Option5);
    virtual INT StopAllVoicesActor(AActor *Actor, INT Option2);
    virtual void StopAllSoundsType(BYTE Type);
    virtual void StopAllSounds();
    virtual void Add_dBInfo_ToSound(AActor *Actor, FLOAT dbValue, USound *Sound, UBOOL bMasking);
    virtual void SetMap(FString SoundMapName);                                  // 42, a guess
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual FLOAT GetSoundPosition(AActor *Actor, USound *Sound);
    virtual void SetVolumeLineValue(INT Line, FLOAT Value);
    virtual FLOAT GetVolumeLineValue(INT Line);
    virtual void SetLevelName(FString MapName);                                  // 48, a guess
    virtual void AddSoundRequest(AActor *Actor, USound *Sound, BYTE Slot, FLOAT Value1,
                                 FLOAT Value2, INT Flags);
    virtual void FlushRequests(AActor *Actor);
    // The effect is passed as a full word (an enumeration, most likely); the script passes a byte.
    virtual void SetReverbEffect(INT Effect, AActor *Actor);
    virtual void VerifyOcclusion();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void SetLaserMicSession(INT Option1);
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void StartFadeOut(FLOAT Option1);
    virtual void VirtualSlot74();
    virtual UBOOL IsGameOver();
    virtual void VirtualSlot76();
    virtual FLOAT GetdBValueFromIntensity(BYTE MI);
    virtual void VirtualSlot78();
    virtual UBOOL StartConversation(AActor *Actor, INT Type, INT Priority);  // 79: 0x293be0
    virtual void NotifyAudioEndConversation(AActor *Actor);
    virtual UBOOL IsAConversationPlaying(AActor *Actor);
    virtual void VirtualSlot82();
    virtual void AddMaskingFadeOut(AActor *Actor);
    virtual void VirtualSlot84();
    virtual void VirtualSlot85();
    virtual void VirtualSlot86();
    virtual void VirtualSlot87();
    virtual void VirtualSlot88();
    virtual void VirtualSlot89();
    virtual void VirtualSlot90();
    virtual void VirtualSlot91();
    virtual void VirtualSlot92();
    virtual void VirtualSlot93();
    virtual void VirtualSlot94();
    virtual void CheckForConversationInterruption(UBOOL bStress);
    virtual void CheckForConversationContinuation();
    virtual void VirtualSlot97();
    virtual void VirtualSlot98();
    virtual void VirtualSlot99();
    virtual void VirtualSlot100(AActor *Actor);                                // called at 0x298040
    virtual void VirtualSlot101();
    virtual void VirtualSlot102();
    virtual void SetVolumes(FLOAT Music, FLOAT Ambient, FLOAT Effects);          // 103, a guess
    virtual void VirtualSlot104(UBOOL bOriginalVoices, UBOOL Option2);           // 104, a guess
};

// VIEW: part of UInteraction, to be joined with input/interactions.h: the menu of a viewport
class UMenuInteraction : public UObject {
public:
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void ShowLoading(UBOOL bShow, const FString &MapName, BYTE Option3);   // 39
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void ShowTip(INT Tip);                                                  // 43
};

// VIEW: part of ActorInputSelector, to be joined with viewport.h
class FMapPlayers : public ActorInputSelector {
public:
    void SetControllerAt(BYTE Index, APlayerController *Controller);    // 0x145a20
    APlayerController *GetControllerAt(BYTE Index);                     // 0x145b00
};

// VIEW: part of CMapList, to be joined with menus/map_list.h
class CLoadedMapList : public CMapList {
public:
    UBOOL SetCurrent(const TCHAR *FileName);            // 0x1e7cc0
};

// VIEW: part of UGameEngine, to be joined with engine.h
class UMapEngine : public UGameEngine {
public:
    // The number of the page and the kind of menu. 0x13d6d0, an export
    void SEC_LoadMenus(INT Page, INT Type, const FURL &URL, UBOOL bVisible, UBOOL Option5);
    void ShowRandomTip();                                                           // 0x13da40
    UBOOL ShowLoading(UBOOL bShow, const FURL &URL, BYTE bPaint, BYTE Option4);      // 0x13d810
    UBOOL OpenMenus(const FURL &URL, UBOOL bVisible, UBOOL Option3);                // 0x140b30
    void SEC_LoadMap(const FURL &URL, FString &Error);                        // 0x13d130, an export
    void SetOnlineGame(UBOOL bNew);                                                 // 0x139dd0
};

// VIEW: part of UGameEngine, to be joined with engine.h: slot 63 takes two bytes.
class UPlayerEngine : public UEngine {
public:
    virtual UBOOL Browse(FURL URL, FString &Error);     // slot 56
    virtual ULevel *LoadMap(const FURL &URL, FString &Error);
    virtual void SaveGame(const TCHAR *Name);
    virtual UBOOL LoadGame(const TCHAR *Name);
    virtual void PaintProgress(INT Option);
    virtual void CancelPending();
    virtual void VirtualSlot62(INT Option);
    // Gives a player of the viewport an actor in the level. 0x143370, the name is a guess
    virtual void SpawnPlayer(UViewport *Viewport, ULevel *Level, BYTE Player, BYTE Session);
};

// Engine.PlayerStart: a place where a player enters the level
class APlayerStart : public AActor {
public:
    BYTE unk_2b4[0x2e8 - 0x2b4];
    APlayerStart *nextPlayerStart;                      // 0x2e8

    DECLARE_LAZY_CLASS_IN(APlayerStart, L"Engine")
};

// VIEW: part of UGlobalInteractionManager, to be joined with
// game/interactions/global_interaction_manager.h
class UGlobalInteractionManager : public UObject {
public:
    UGlobalInteractionManager();                        // 0x9cc80

    BYTE unk_28[0x44 - 0x28];

    DECLARE_LAZY_CLASS_IN(UGlobalInteractionManager, L"Engine")
};

// VIEW: part of Quazal::PlayerInput, to be joined with netz/player_input_definition.h
namespace Quazal {
class PlayerInput {
public:
    BYTE unk_0[0x1c80];
    INT  Player;                                        // 0x1c80, the number of the player
    INT  Session;                                       // 0x1c84, a guess
};
}

extern Quazal::PlayerInput *GPlayerInputs[2];           // 0x111fa2cc
extern INT GUnk_11223750;                               // 0x11223750
extern INT GUnk_11223754;                               // 0x11223754
extern DWORD GUnk_11312048;                         // flags in front of UObject::PrivateStaticClass
extern UBOOL GDeviceCanLoad;                            // 0x11232820
extern UBOOL GRemoveUnusedMeshes;                       // 0x112327e4
extern UBOOL GIsEditor;
extern UBOOL GIsClient;                                 // 0x112327a0
extern SQWORD GFrameTime;                               // 0x111c8b38

void UnkNoOp();                                         // 0x3ed8d0, empty in this build
void StopPhysics();                                     // 0x177e20
void StartPhysics();                                    // 0x1783a0
void ResetLoaders(UObject *Package, UBOOL bDynamicOnly, UBOOL bForceLazyLoad);      // 0x3e14e0
void CollectGarbage(DWORD KeepFlags, UBOOL Option2);    // 0x3dc720
UBOOL FindMapFile(const TCHAR *Name, const TCHAR *Option2, TCHAR *Result);          // 0x3cf4b0
FString GetDefaultMapExtension();                       // 0x1d2090
void LoadPhysicsFile(const TCHAR *Filename);            // 0x8bf40
UBOOL IsSessionRequested();                             // 0x5b860
FMatchSettings *GetRequestedSettings();                 // 0x5b830
void SetSessionEnded(UBOOL bEnded);                // 0x5b910, sets 0x111f55ec under a lock; a guess
void ForgetSession();                                   // 0x5d7d0
UBOOL StartSession(INT PlayerCount, INT Timeout);       // 0x62610

#endif // CAMPAIGN_ENGINE_LOAD_MAP_VIEWS_H
