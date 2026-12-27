// viewport_command_types.h -- the engine classes the viewport's console commands reach
//
// Class names come from the class registrations and script member names from the script packages.
// Offsets come from the function at 0x10b3b0. Members without a script name are ours or stay
// unk_<offset>.
#ifndef VERSUS_ENGINE_VIEWPORT_COMMAND_TYPES_H
#define VERSUS_ENGINE_VIEWPORT_COMMAND_TYPES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/exec.h"
#include "../core/name.h"
#include "../core/containers.h"
#include "../core/qword.h"

extern "C" {
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
__declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);
}
inline INT appStrlen(const TCHAR *Text) { return (INT)wcslen(Text); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }
template <class T> inline T Min(const T A, const T B) { return (A < B) ? A : B; }

#include "../core/name_table.h"
#include "../core/file_manager.h"
#include "../math/core_math.h"
#include "../actor/actor_types.h"

#include "../core/string_output_device.h"

#include "../core/mem_stack.h"
#include "../object/object.h"
#include "url.h"
#include "../net/network_notify.h"
#include "interactions.h"
#include "../input/input.h"
#include "../actor/game_info.h"
#include "../actor/pawn.h"
#include "../actor/controller.h"
#include "../net/net_driver.h"
#include "../object/uclass.h"
void *operator new(unsigned int Size, FMemStack &Mem, INT Count = 1, INT Align = 8);

class FFileManager;

#define SLOT(n) virtual void VirtualSlot##n();

enum { CPF_Config = 0x4000 };

// The object that holds the default values of a class.
template <class T> inline T *GetDefault() { return (T *)&T::StaticClass()->Defaults(0); }

struct FSnapCameraFloorStruct;

class ULevel : public UObject, public FNetworkNotify {
public:
    TArray<AActor *> Actors;            // +0x2c
    BYTE             unk_38[0xec - 0x38];
    UNetDriver      *NetDriver;         // +0xec
    class UEngine   *Engine;            // +0xf0
    FURL             URL;               // +0xf4
};

class UViewport;

class URenderDevice : public UObject, public FExec {
public:
    SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27)
    virtual UBOOL SetRes(UViewport *Viewport, INT NewX, INT NewY, UBOOL bFullscreen,
                         INT ColorBytes, UBOOL bSaveSize);              // +0x70
    SLOT(29) SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37)
    virtual void ReadPixels(UViewport *Viewport, FColor *Pixels);       // +0x98, name inferred
};

class UViewport : public UPlayer {
public:
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual void ReadInput(FLOAT DeltaSeconds);
    SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31) SLOT(32)
    SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37)
    virtual UBOOL IsFullscreen();       // +0x98
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    void ExecMacro(const TCHAR *Filename, FOutputDevice &Ar);

    class UCanvas *Canvas;              // +0x68
    UInput        *Input;
    URenderDevice *RenDev;              // +0x70
    BYTE           unk_74[0xa0 - 0x74];
    INT            SizeX;               // +0xa0
    INT            SizeY;
    BYTE           unk_a8[0xe0 - 0xa8];
    UBOOL          bUseReferenceRasterizer;     // +0xe0, name inferred from its command
    BYTE           unk_e4[0x114 - 0xe4];
    UBOOL          bLetterBox;          // +0x114
    FLOAT          DesiredAspectRatio;
};
#undef SLOT

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL ParseToken(const TCHAR *&Stream, TCHAR *Result, INT MaxLen, UBOOL UseEscape);
TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh = 0);
void appClipboardCopy(const TCHAR *Str);
UBOOL appCreateBitmap(const TCHAR *Pattern, INT Width, INT Height, DWORD *Data,
                      FFileManager *FileManager, TCHAR *OutFilename = 0);
DOUBLE appAtof(const TCHAR *Text);

#endif // VERSUS_VIEWPORT_COMMAND_TYPES_H
