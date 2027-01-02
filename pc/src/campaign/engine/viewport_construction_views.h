// viewport_construction_views.h -- UPlayer and UViewport as their constructors see them
//
// VIEW: part of UPlayer, UViewport, FViewportPlayer and ActorInputSelector, to be joined with viewport.h: the constructor
// of UPlayer is a call, that of FViewportPlayer clears its members in another order.
//
// The members of UPlayer are the script class's. The slots of UViewport were read from its table
// at 0x110d6698 and the Windows viewport's at 0x111300d0: most are pure here. Names of slots come
// from the guard texts of the shipped Versus editor where the code agrees. Members named
// unk_<offset> are not identified.
#ifndef CAMPAIGN_ENGINE_VIEWPORT_H
#define CAMPAIGN_ENGINE_VIEWPORT_H
#define CAMPAIGN_PLAYER_H       // the older header with the same classes

#include "../core/containers.h"
#include "../core/output_device.h"
#include "../math/core_math.h"
#include "../object/class.h"
#include "../object/subsystem.h"

class APlayerController;
class FRenderInterface;
class UCanvas;
class UInput;
class UInteraction;
class UInteractionMaster;
class URenderDevice;
class UViewport;

// Engine.Player: 0x58 bytes, 29 virtual functions, the FOutputDevice table at 0x28 and the FExec
// table at 0x2c
class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    UPlayer();                                                  // 0x1398c0
    virtual ~UPlayer();
    virtual void ReadInput(FLOAT DeltaSeconds) = 0;             // slot 24
    virtual void VirtualSlot25(INT Option1, INT Option2) = 0;   // 25 to 28 do nothing on Windows
    virtual UBOOL VirtualSlot26() = 0;
    virtual UBOOL VirtualSlot27(INT Option1, INT Option2, INT Option3) = 0;
    virtual UBOOL VirtualSlot28(INT Option1, INT Option2, INT Option3, INT Option4, INT Option5) = 0;

    virtual void Destroy();
    // FOutputDevice
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    // FExec
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    APlayerController             *Actor;                       // 0x30
    UInteraction                  *Console;                     // 0x34
    BITFIELD                       bWindowsMouseAvailable : 1;  // 0x38
    BITFIELD                       bShowWindowsMouse : 1;
    BITFIELD                       bSuspendPrecaching : 1;
    FLOAT                          WindowsMouseX;               // 0x3c
    FLOAT                          WindowsMouseY;               // 0x40
    BYTE                           SelectedCursor;              // 0x44
    UInteractionMaster            *InteractionMaster;           // 0x48
    TArrayNoInit<UInteraction *>   LocalInteractions;           // 0x4c

    DECLARE_LAZY_CLASS_IN(UPlayer, L"Engine")
};

// One player of a viewport ("viewPortPlayer" is the tag of its allocation). The name is invented.
struct FViewportPlayer {
    FViewportPlayer()
    {
        Actor = 0;
        Input = 0;
        unk_0 = 0;
        unk_1 = 0;
        unk_2 = 0;
    }

    BYTE               unk_0;
    BYTE               unk_1;
    BYTE               unk_2;
    APlayerController *Actor;   // 0x4, a guess
    UInput            *Input;   // 0x8
};

// Chooses the player whose input and camera are current ("ActorInputSelector" is the tag of its
// allocation).
class ActorInputSelector {
public:
    ActorInputSelector(UViewport *InViewport);
    ~ActorInputSelector();

    INT AddPlayer();            // adds a player and returns its index; the name is invented
    // The controller or the input of the player with this number, 0 when there is none. The names are invented.
    BYTE GetPlayerCount();                          // 0x145e10
    APlayerController *GetController(BYTE Player);  // 0x145b50
    UInput *GetInput(BYTE Player);                  // 0x145c10
    UInput *GetInputAt(BYTE Index);                 // 0x145bf0, by the place in the list
    APlayerController *GetControllerOf(UInput *InInput);    // 0x145b90, the player who uses this input
    APlayerController *GetFirstController();                // 0x145af0
    UBOOL SelectPlayer(BYTE Player);                // 0x145c90, makes a player the current one of the viewport
    UBOOL SelectPlayer(BYTE Player, UBOOL bOnlyMarked);     // 0x145d10
    // Both are in line in the constructor of UViewport; the names are invented.
    void SetInput(BYTE Index, UInput *NewInput)
    {
        FViewportPlayer *Player = Players(Index);
        if (Player)
            Player->Input = NewInput;
    }
    UInput *GetFirstInput() { return Players.Num() > 0 ? Players(0)->Input : 0; }

    TArray<FViewportPlayer *> Players;      // 0x0
    UViewport                *Viewport;     // 0xc
    INT                       unk_10;       // 1 with CAM on the command line, otherwise -1
};

#pragma pack(push, 4)

// Engine.Viewport: 0x1f0 bytes, 71 virtual functions
class UViewport : public UPlayer {
public:
    UViewport(INT PlayerCount = 0);                             // 0x146b30
    virtual ~UViewport();
    virtual void Destroy();
    virtual void ReadInput(FLOAT DeltaSeconds);
    virtual void VirtualSlot29(INT Option);                     // sets a member of Input
    virtual UBOOL VirtualSlot30(INT Key, INT Action, FLOAT Delta);  // tells the engine of an input event
    virtual void VirtualSlot31(INT Option) = 0;
    virtual UBOOL Lock(BYTE *HitData, INT *HitSize);            // slot 32
    virtual void Unlock();                                      // slot 33, name taken from the editor
    virtual void Present(UBOOL bBlit);                          // slot 34
    virtual UBOOL VirtualSlot35(UBOOL New);                     // sets unk_b4, returns the old value
    virtual UBOOL IsFullscreen() = 0;                           // slot 36, the name is invented
    virtual UBOOL VirtualSlot37(DWORD BlitFlags, INT NewX, INT NewY) = 0;
    virtual UBOOL VirtualSlot38(DWORD BlitFlags, INT NewX, INT NewY) = 0;
    virtual void SetModeCursor() = 0;                           // slot 39
    virtual void UpdateWindowFrame() = 0;                       // slot 40
    virtual void OpenWindow(DWORD ParentWindow, UBOOL bTemporary, INT NewX, INT NewY, INT OpenX,
                            INT OpenY) = 0;                     // slot 41
    virtual void CloseWindow() = 0;                             // slot 42
    virtual void UpdateInput(UBOOL bReset) = 0;                 // slot 43
    virtual UBOOL IsKeyDown(INT Key);                           // slot 44, the name is invented
    virtual void *GetWindow() = 0;                              // slot 45, the window handle
    virtual INT VirtualSlot46(INT Option) = 0;
    virtual INT VirtualSlot47() = 0;                            // 47 to 54 read and write
    virtual void VirtualSlot48(INT New) = 0;                    // four members of the Windows
    virtual INT VirtualSlot49() = 0;                            // viewport at 0x288
    virtual void VirtualSlot50(INT New) = 0;
    virtual INT VirtualSlot51() = 0;
    virtual void VirtualSlot52(INT New) = 0;
    virtual INT VirtualSlot53() = 0;
    virtual void VirtualSlot54(INT New) = 0;
    virtual INT VirtualSlot55() = 0;
    virtual INT VirtualSlot56() = 0;
    virtual INT VirtualSlot57() = 0;
    virtual INT VirtualSlot58();
    virtual void SetMouseCapture(UBOOL bCapture, UBOOL bClip, UBOOL bFocusOnly) = 0;    // slot 59
    virtual void Repaint(UBOOL bBlit) = 0;                      // slot 60
    virtual void TryRenderDevice(const TCHAR *ClassName, INT NewX, INT NewY, UBOOL bFullscreen);
    virtual void VirtualSlot62();                               // the player takes the bindings of the joystick
    virtual void VirtualSlot63();                               // and gives its own to the joystick
    // Opens the menu interaction of a kind (1 to 3) and keeps it in MenuInteraction.
    virtual UBOOL VirtualSlot64(INT Kind, BYTE Option2, UBOOL Option3, UBOOL Option4);
    virtual UBOOL VirtualSlot65();                              // removes that interaction again
    virtual UBOOL VirtualSlot66();                              // asks it for its slot 26
    virtual void VirtualSlot67(INT Option1, INT Option2);
    virtual INT VirtualSlot68();
    virtual INT VirtualSlot69(INT Option1, INT Option2);
    virtual void VirtualSlot70() = 0;

    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    void ExecMacro(const TCHAR *Filename, FOutputDevice &Ar);   // 0x146070

    UCanvas            *Canvas;             // 0x58
    UInput             *Input;              // 0x5c, the input of the first player
    URenderDevice      *RenDev;             // 0x60
    ActorInputSelector *InputSelector;      // 0x64
    UBOOL               unk_68;             // set by ReadInput
    UInteraction       *MenuInteraction;    // 0x6c, the name is invented
    INT                 MenuKind;           // 0x70, the name is invented
    INT                 unk_74;
    BYTE                unk_78[0x8];
    DOUBLE              LastUpdateTime;     // 0x80, the name is invented
    INT                 unk_88;
    INT                 SizeX;              // 0x8c, width in pixels (execViewportSizeX)
    INT                 SizeY;              // 0x90, height in pixels (execViewportSizeY)
    INT                 unk_94;
    INT                 unk_98;
    FLOAT               unk_9c;
    FLOAT               unk_a0;
    INT                 ColorBytes;         // 0xa4
    INT                 FrameCount;         // 0xa8, counts the calls of Lock
    INT                 unk_ac;             // kept by the Windows viewport while it fills the screen
    UBOOL               bCurrent;           // 0xb0
    UBOOL               unk_b4;
    DWORD               unk_b8;
    BYTE                unk_bc[0x4];
    FVector             MousePosition;      // 0xc0, the name is taken over from Versus
    FVector             unk_cc;
    BYTE                unk_d8[0x24];
    INT                 unk_fc;
    INT                 unk_100;
    BYTE                unk_104[0x4];
    FVector             unk_108;
    FVector             unk_114;
    INT                 unk_120;
    INT                 unk_124;
    INT                 unk_128;
    BYTE                unk_12c[0x24];
    INT                 unk_150;
    FLOAT               unk_154;
    INT                 TravelType;         // 0x158, these five are set by SetClientTravel
    FStringNoInit       TravelURL;          // 0x15c
    FStringNoInit       unk_168;
    UBOOL               bTravelItems;       // 0x174
    DOUBLE              CurrentTime;        // 0x178, the engine's time at the last Lock
    DOUBLE              LevelTime;          // 0x180, the level's time at the last Lock
    BYTE               *ScreenPointer;      // 0x188, the picture in memory; the name is that of Versus
    INT                 unk_18c;            // the width at the last Lock
    FRenderInterface   *RI;                 // 0x190, null when the lock failed
    INT                 unk_194;
    BYTE                unk_198[0x4];
    UBOOL               bHitTesting;        // 0x19c
    BYTE                unk_1a0[0x10];
    TArray<INT>         unk_1b0;            // elements of 4 bytes, type not known
    // What the camera of an editor viewport shows, kept while its level is replaced (0x1308f0). The names are invented.
    FLOAT               SavedOrthoZoom;     // 0x1bc
    FLOAT               SavedFovAngle;
    INT                 SavedShowFlags;     // 0x1c4
    INT                 SavedRendMap;
    INT                 SavedMisc1;         // 0x1cc
    INT                 SavedMisc2;
    BYTE                unk_1d4;
    INT                 unk_1d8;
    INT                 unk_1dc;
    INT                 unk_1e0;
    INT                 unk_1e4;
    BYTE                unk_1e8;
    INT                 unk_1ec;

    DECLARE_LAZY_CLASS_IN(UViewport, L"Engine")
};

#pragma pack(pop)

#endif // CAMPAIGN_ENGINE_VIEWPORT_H
