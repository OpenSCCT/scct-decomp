// game_flow_screens.h -- FGameFlow with its members: the way through menus, loading screens, films and maps
//
// The derived class is named by the tag under which it is allocated ("FGameFlow", 0x108 bytes). The names of its
// base, of the methods and of the members are invented. The tables are at 0x110ba958 and 0x110ba9c0.
#ifndef CAMPAIGN_ENGINE_GAME_FLOW_SCREENS_H
#define CAMPAIGN_ENGINE_GAME_FLOW_SCREENS_H
#define CAMPAIGN_ENGINE_GAME_FLOW_H     // the shared header with the first members of the same class

#include "../actor/controllers.h"
#include "../core/containers.h"
#include "../core/file_manager.h"
#include "../menus/map_list.h"
#include "../render/render_device.h"
#include "client.h"
#include "engine.h"
#include "viewport.h"

// VIEW: part of UGameEngine, to be joined with engine/engine.h
class UFlowEngine : public UGameEngine {
public:
    void SetPresentPending(UBOOL bPending);                 // 0x13d880
    void DrawProgressBar(FLOAT Fraction, UBOOL bPresent);   // 0x13d8d0
};

// VIEW: part of APlayerController, to be joined with actor/controllers.h
class AFlowController : public APlayerController {
public:
    void StopRenderWorld(UBOOL bStop);                      // 0x103800
};

class AGameInfo;

#pragma pack(push, 4)

// A variable of the player that the game keeps from one map to the next.
struct FKeptVariable {
    UProperty *Property;
    INT        Value;
};

// The variables that are kept, and room for the values of a saved game.
class FKeptVariables {
public:
    INT Read(const INT *Source, INT Size);                  // 0x175b30
    INT Write(INT *Dest, INT Size);                         // 0x175b70
    INT ReadSaved() { return Read((INT *)Saved, sizeof(Saved)); }
    INT SetSaved(const BYTE *Source, INT Size);             // 0x175bc0
    INT Apply(INT Group);                                   // 0x176570
    INT Fetch(INT Group);                                   // 0x176880
    INT Clear(INT Group);                                   // 0x176b90
    INT SetOwner(AGameInfo *Game);                     // 0x177560

    UObject              *Owner;        // 0x00
    TArray<FKeptVariable> Values;       // 0x04
    BYTE                  Saved[0x78];  // 0x10
};

// What the flow does next.
enum EFlowState {
    FLOW_None,
    FLOW_Play,
    FLOW_Wait,
    FLOW_Start,
    FLOW_Intro
};

class FGameFlowBase {
public:
    FGameFlowBase();                                        // 0x1c7c0
    virtual ~FGameFlowBase() {}
    virtual void Exit();                                    // 1, 0x1754c0
    virtual void Reset(UBOOL bAll);                         // 2, 0x1754f0
    virtual void SetEngine(UGameEngine *InEngine);          // 3, 0x175a70
    virtual void VirtualSlot4(INT Option) {}
    virtual void Tick(INT NewState, const TCHAR *NewURL);   // 5, 0x1776e0
    virtual INT PlayVideo(const TCHAR *Name, UBOOL bCanSkip, BYTE Option3, INT Option4, UBOOL bCentered, BYTE bStop)
    {
        return 0;
    }
    virtual INT PlayFullVideo(const TCHAR *Name, INT Option2, INT Option3, INT Option4) { return 0; }
    virtual INT ShowPicture(const TCHAR *Name, INT Option2, INT Option3, INT Option4) { return 0; }
    virtual INT VirtualSlot9(INT Option1, INT Option2, INT Option3, INT Option4) { return 0; }
    virtual INT VirtualSlot10(INT Option) { return 0; }
    virtual INT VirtualSlot11(INT Option) { return 0; }
    virtual void VirtualSlot12() = 0;
    virtual void VirtualSlot13() = 0;
    virtual UBOOL VirtualSlot14() = 0;
    virtual INT VirtualSlot15(INT Option1, INT Option2) { return 0; }
    virtual UBOOL IsSkipKeyDown() { return 0; }             // 16
    virtual void ClearKeys() {}                             // 17
    virtual UViewport *GetViewport()                        // 18, 0x1c930
    {
        return Engine && Engine->Client && Engine->Client->Viewports.Num() ? Engine->Client->Viewports(0) : 0;
    }
    virtual UInput *GetInput() { return GetViewport() ? GetViewport()->Input : 0; }
    virtual void ShowLoadStage(INT Stage) {}                // 20
    virtual void ShowStartStage(INT Stage) {}               // 21
    virtual void VirtualSlot22(INT Option1, INT Option2) = 0;
    virtual void VirtualSlot23() = 0;
    virtual void VirtualSlot24() = 0;

    void SetClock(DOUBLE Time);                             // 0x175560
    void Travel(const TCHAR *NewURL);                       // 0x175aa0
    INT GetNextMap(INT Id);                                 // 0x175af0
    void BlockPlayer(UBOOL bPause);                         // 0x175c10
    void SetURL(const TCHAR *Text, UBOOL bAppend);          // 0x175c70
    void ParseURL(const TCHAR *Text);                       // 0x177590

    UFlowEngine    *Engine;             // 0x04
    BYTE            unk_8[0x8];
    FKeptVariables  Kept;               // 0x10
    INT             State;              // 0x98
    INT             unk_9c;
    UBOOL           bFromSave;          // 0xa0, the map belongs to a saved game
    UBOOL           bIntroPlayed;       // 0xa4
    INT             unk_a8;
    UBOOL           bClearKept;         // 0xac
    INT             unk_b0;
    BYTE            unk_b4[0x14];
    FString         URL;                // 0xc8
    URenderDevice  *RenDev;             // 0xd4
    UViewport      *Viewport;           // 0xd8
    DOUBLE          StartTime;          // 0xdc
    UBOOL           bMenuMap;           // 0xe4
    INT             FramesLeft;         // 0xe8
    BYTE            unk_ec;
    UBOOL           bExited;            // 0xf0
};

class FGameFlow : public FGameFlowBase {
public:
    // Reads a TGA picture into a new or given texture: a part of it, XL by YL pixels from X and Y on. 0x175f10
    UBOOL LoadPicture(UTexture **Texture, FString Name, INT USize, INT VSize, INT X, INT Y, INT XL, INT YL);

    virtual void Reset(UBOOL bAll);                         // 2, 0x1755d0
    virtual INT PlayVideo(const TCHAR *Name, UBOOL bCanSkip, BYTE Option3, INT Option4, UBOOL bCentered, BYTE bStop);
    virtual INT PlayFullVideo(const TCHAR *Name, INT Option2, INT Option3, INT Option4);    // 7, 0x175730
    virtual INT ShowPicture(const TCHAR *Name, INT Option2, INT Option3, INT Option4);      // 8, 0x1763e0
    virtual void VirtualSlot12() {}
    virtual void VirtualSlot13() {}
    virtual UBOOL VirtualSlot14() { return 1; }
    virtual UBOOL IsSkipKeyDown();                          // 16, 0x175630
    virtual void ClearKeys();                               // 17, 0x175600
    virtual void ShowLoadStage(INT Stage);                  // 20, 0x175770
    virtual void ShowStartStage(INT Stage);                 // 21, 0x175860
    virtual void VirtualSlot22(INT Option1, INT Option2) {}
    virtual void VirtualSlot23() {}
    virtual void VirtualSlot24() {}

    INT             unk_f4;
    UBOOL           bEnterSeen;         // 0xf8, the key has been up since the film began; the same for the next three
    UBOOL           bEscapeSeen;        // 0xfc
    UBOOL           bSpaceSeen;         // 0x100
    UBOOL           bAltSeen;           // 0x104
};

#pragma pack(pop)

extern FGameFlow *GGameFlow;            // 0x111fa2c8

FString GetScreenFolder(UBOOL bFullPath);                   // 0x175cf0
FString GetVideoFolder(UBOOL bFullPath);                    // 0x175d30

#endif // CAMPAIGN_ENGINE_GAME_FLOW_SCREENS_H
