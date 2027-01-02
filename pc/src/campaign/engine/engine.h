// engine.h -- UEngine and UGameEngine, the objects that run the program
#ifndef CAMPAIGN_ENGINE_ENGINE_H
#define CAMPAIGN_ENGINE_ENGINE_H

#include "../core/containers.h"
#include "../object/subsystem.h"
#include "url.h"

class CProfileManager;
class UAudioSubsystem;
class UClient;
class ULevel;
class UPlayer;
class UPrimitive;
class URenderDevice;
class UViewport;

// Engine.Engine: 0x17c bytes, 56 virtual functions
class UEngine : public USubsystem {
public:
    virtual ~UEngine();
    virtual void Init();                                // slot 25
    virtual void Exit();
    virtual void Flush(UBOOL bAllowPrecache);           // 0x139c40
    virtual void UpdateGamma();                         // 0x139c70
    virtual void RestoreGamma();                        // 0x139c80
    virtual UBOOL Key(UViewport *Viewport, INT Key);    // slot 30, 0x139cc0
    virtual UBOOL InputEvent(UViewport *Viewport, INT Key, INT Action, FLOAT Delta);
    virtual void Draw(UViewport *Viewport, UBOOL bBlit, BYTE *HitData, INT *HitSize, INT Option5) = 0;
    virtual void MouseDelta(UViewport *Viewport, DWORD Buttons, FLOAT DX, FLOAT DY) = 0;
    // Keeps the place of the mouse in the viewport. The name is taken over from Versus.
    virtual void MousePosition(UViewport *Viewport, DWORD Buttons, FLOAT X, FLOAT Y) = 0;
    // The mouse in the editor: its wheel, a button that goes down and one that comes up. The names are invented.
    virtual void MouseWheel(UViewport *Viewport, DWORD Buttons, INT Delta) = 0;
    virtual void MouseDown(UViewport *Viewport, DWORD Buttons, FLOAT X, FLOAT Y) = 0;
    virtual void MouseUp(UViewport *Viewport, DWORD Buttons, INT X, INT Y) = 0;
    virtual void SetClientTravel(UPlayer *Player, const TCHAR *NextURL, UBOOL bItems, INT TravelType,
                                 const TCHAR *Option5) = 0;
    virtual INT ChallengeResponse(INT Challenge) = 0;   // slot 39
    virtual FLOAT GetMaxTickRate();                     // slot 40
    virtual INT VirtualSlot41();                        // 0x13b140
    virtual void SetProgress(const TCHAR *Text1, const TCHAR *Text2, FLOAT Seconds) = 0;
    // The current viewport, or the client's when none has the focus. The name is invented.
    virtual UViewport *GetCurrentViewport();            // slot 43, 0x13a730
    virtual INT VirtualSlot44();                        // 44 to 50 do nothing in the game
    virtual void VirtualSlot45(const FVector &Place);   // where in the level the mouse went down
    virtual void VirtualSlot46(INT Option);
    virtual INT EdGetCursor(UViewport *Viewport);       // slot 47, name taken over from Versus
    virtual INT VirtualSlot48();
    virtual UBOOL KeepsCursorFree(UViewport *Viewport); // slot 49, name taken over from Versus
    virtual void VirtualSlot50(INT Option1, INT Option2, INT Option3);
    // Ends the interactions of every player of a client. A guess.
    virtual void VirtualSlot51(UClient *InClient);
    // The time in seconds, or that of the demo while one is recorded or played. The name is invented.
    virtual DOUBLE GetSeconds();                        // slot 52, 0x13b200
    virtual void VirtualSlot53(INT Option);             // 0x13d490
    virtual UBOOL VirtualSlot54();                      // 0x140a80, whether the menu map is loaded
    virtual void VirtualSlot55();

    void StaticConstructor();                           // 0x13a4f0

    // Whether the game runs with another one. The name is invented.
    UBOOL IsOnlineGame() const { return bMultiplayer && bOnline; }  // 0x6950

    UClass *AudioDevice;  // 0x2c
    UClass *Console;  // 0x30
    UClass *DefaultMenu;  // 0x34
    UClass *DefaultPlayerMenu;  // 0x38
    UClass *Language;  // 0x3c
    UPrimitive *Cylinder;  // 0x40
    UClient *Client;  // 0x44
    UAudioSubsystem *Audio;  // 0x48
    URenderDevice *GRenDev;  // 0x4c
    INT Stats;  // 0x50
    INT bShowFrameRate;  // 0x54
    INT bShowVersionString;  // 0x58
    INT bShowRenderStats;  // 0x5c
    INT bShowGPUStats;  // 0x60
    INT bShowHardwareStats;  // 0x64
    INT bShowGameStats;  // 0x68
    INT bShowOldGameStats;  // 0x6c
    INT bShowOutputDebug;  // 0x70
    INT bShowAnimStats;  // 0x74
    INT bAccumulateStats;  // 0x78
    INT bShowXboxMemStats;  // 0x7c
    INT bShowLightStats;  // 0x80
    INT bShowTextureStats;  // 0x84
    INT bShowSkinningStats;  // 0x88
    INT bShowSoundStats;  // 0x8c
    INT bShowAIStats;  // 0x90
    INT bShowDLStats;  // 0x94
    INT bShowMiscStats;  // 0x98
    INT bToggleShadowSmooth;  // 0x9c
    INT iShowPatternStatusIndex;  // 0xa0
    INT bOnline;  // 0xa4
    INT bMultiplayer;  // 0xa8
    INT bMenuRendering;  // 0xac
    INT netRole;  // 0xb0
    INT netInstanceID;  // 0xb4
    INT bRecordReplay;  // 0xb8
    INT bIsGamePaused;  // 0xbc
    INT bIsPauseLocal;  // 0xc0
    INT TickCycles;  // 0xc4
    INT CacheSizeMegs;  // 0xc8
    UBOOL UseSound;  // 0xcc, one bit in the script class
    FLOAT CurrentTickRate;  // 0xd0
    FStringNoInit LaunchData;  // 0xd4
    FStringNoInit SavegameName;  // 0xe0
    INT bWantsSavegame;  // 0xec
    INT bWantsLoadgame;  // 0xf0
    UBOOL bCanStopVideo;  // 0xf4, one bit in the script class, written as a word
    FColor C_WorldBox;  // 0xf8
    FColor C_GroundPlane;  // 0xfc
    FColor C_GroundHighlight;  // 0x100
    FColor C_BrushWire;  // 0x104
    FColor C_Pivot;  // 0x108
    FColor C_Select;  // 0x10c
    FColor C_Current;  // 0x110
    FColor C_AddWire;  // 0x114
    FColor C_SubtractWire;  // 0x118
    FColor C_GreyWire;  // 0x11c
    FColor C_BrushVertex;  // 0x120
    FColor C_BrushSnap;  // 0x124
    FColor C_Invalid;  // 0x128
    FColor C_ActorWire;  // 0x12c
    FColor C_ActorHiWire;  // 0x130
    FColor C_Black;  // 0x134
    FColor C_White;  // 0x138
    FColor C_Mask;  // 0x13c
    FColor C_SemiSolidWire;  // 0x140
    FColor C_NonSolidWire;  // 0x144
    FColor C_WireBackground;  // 0x148
    FColor C_WireGridAxis;  // 0x14c
    FColor C_ActorArrow;  // 0x150
    FColor C_ScaleBox;  // 0x154
    FColor C_ScaleBoxHi;  // 0x158
    FColor C_ZoneWire;  // 0x15c
    FColor C_Mover;  // 0x160
    FColor C_OrthoBackground;  // 0x164
    FColor C_StaticMesh;  // 0x168
    FColor C_Volume;  // 0x16c
    FColor C_BlockingVolume;  // 0x170
    FColor C_ConstraintLine;  // 0x174
    FColor C_AnimMesh;  // 0x178

    DECLARE_LAZY_CLASS_IN(UEngine, L"Engine")
};

// Engine.GameEngine: 0x1e0 bytes
class UGameEngine : public UEngine {
public:
    UGameEngine();                                      // 0x143120
    virtual void Tick(FLOAT DeltaSeconds);              // 0x143920
    virtual void Init();                                // 0x143f60
    virtual void Exit();                                // 0x13e180
    virtual void Draw(UViewport *Viewport, UBOOL bBlit, BYTE *HitData, INT *HitSize, INT Option5);
    virtual void MouseDelta(UViewport *Viewport, DWORD Buttons, FLOAT DX, FLOAT DY);
    virtual void MousePosition(UViewport *Viewport, DWORD Buttons, FLOAT X, FLOAT Y);
    virtual void MouseWheel(UViewport *Viewport, DWORD Buttons, INT Delta);
    virtual void MouseDown(UViewport *Viewport, DWORD Buttons, FLOAT X, FLOAT Y);
    virtual void MouseUp(UViewport *Viewport, DWORD Buttons, INT X, INT Y);
    virtual void SetClientTravel(UPlayer *Player, const TCHAR *NextURL, UBOOL bItems, INT TravelType,
                                 const TCHAR *Option5);
    virtual INT ChallengeResponse(INT Challenge);
    virtual FLOAT GetMaxTickRate();
    virtual void SetProgress(const TCHAR *Text1, const TCHAR *Text2, FLOAT Seconds);
    virtual void VirtualSlot53(INT Option);
    virtual UBOOL VirtualSlot54();
    virtual void VirtualSlot55();
    // Order and names of the next ones follow Versus; the parameters fit the retail stack sizes.
    virtual UBOOL Browse(FURL URL, FString &Error);     // slot 56, 0x143530
    virtual ULevel *LoadMap(const FURL &URL, FString &Error);               // slot 57, 0x140ee0
    virtual void SaveGame(const TCHAR *Name);           // slot 58, 0x144ee0
    virtual UBOOL LoadGame(const TCHAR *Name);          // slot 59, 0x13fac0
    virtual void PaintProgress(INT Option);             // slot 60, 0x13cfa0, a guess
    virtual void CancelPending();                       // slot 61, 0x13c7b0, a guess
    virtual void VirtualSlot62(INT Option);             // 0x140550
    virtual void VirtualSlot63(INT Option1, INT Option2, INT Option3, INT Option4);    // 0x143370
    virtual void StopRenderWorld(UBOOL bStop);          // slot 64, 0x13c9b0, the name is invented
    virtual UBOOL VirtualSlot65();                      // 65 to 72 control the video player
    virtual UBOOL VirtualSlot66();
    virtual INT VirtualSlot67(INT Option1, INT Option2);
    virtual UBOOL VirtualSlot68();
    virtual UBOOL VirtualSlot69();
    virtual UBOOL VirtualSlot70(INT Option);
    virtual void VirtualSlot71(INT Option);
    virtual void VirtualSlot72(INT Option1, FLOAT Option2);

    ULevel *GLevel;  // 0x17c
    ULevel *GEntry;  // 0x180
    FURL LastURL;  // 0x184
    INT GameStats;  // 0x1c8
    DWORD FramePresentPending : 1;  // 0x1cc
    DWORD m_bStopRenderWorld : 1;
    DWORD m_bRenderUpdateRequested : 1;
    DWORD m_bNetworkConnected : 1;
    DWORD m_bGameStart : 1;
    DWORD m_bGameWasAlreadyPaused : 1;
    DWORD m_bEnginePause : 1;
    FLOAT m_fNetworkStatusCheckTime;  // 0x1d0
    CProfileManager *m_pProfileManager;  // 0x1d4
    INT m_iRandomTip;  // 0x1d8
    INT m_mapChanged;  // 0x1dc

    DECLARE_LAZY_CLASS_IN(UGameEngine, L"Engine")
};

extern UEngine *GEngine;                // 0x11232828

#endif // CAMPAIGN_ENGINE_ENGINE_H
