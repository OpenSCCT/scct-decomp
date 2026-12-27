// player.h -- Engine.Player, the one who plays: a viewport or a network connection
#ifndef VERSUS_ENGINE_PLAYER_H
#define VERSUS_ENGINE_PLAYER_H

#include "../object/object.h"
#include "../core/containers.h"
#include "../core/exec.h"

class APlayerController;
class UBaseGUIController;
class UInteraction;
class UInteractionMaster;

// 0x68 bytes. The members are those of the script class, whose vfOut and vfExec are the two bases
// at 0x28 and 0x2c. FOutputDevice::Serialize stays pure here: slot 0 of the table at 0x10c03c30.
class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    virtual ~UPlayer();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void ReadInput(FLOAT DeltaSeconds) = 0;
    virtual void VirtualSlot23() {}
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    static UClass PrivateStaticClass;
    static UClass *StaticClass();                   // in player_class.h

    APlayerController *Actor;                       // 0x30
    UInteraction *Console;
    BITFIELD bWindowsMouseAvailable : 1;            // 0x38
    BITFIELD bShowWindowsMouse : 1;
    BITFIELD bSuspendPrecaching : 1;
    BITFIELD bIsChattingInLobby : 1;
    FLOAT WindowsMouseX;                            // 0x3c
    FLOAT WindowsMouseY;
    INT CurrentNetSpeed;                            // 0x44
    INT ConfiguredInternetSpeed;
    INT ConfiguredLanSpeed;
    BYTE SelectedCursor;                            // 0x50
    UInteractionMaster *InteractionMaster;          // 0x54
    TArrayNoInit<UInteraction *> LocalInteractions; // 0x58
    UBaseGUIController *GUIController;              // 0x64
};

#endif // VERSUS_ENGINE_PLAYER_H
