// viewport_classes.h -- a player and the viewport it looks through
//
// Offsets come from the retail code at 0x1064b0 and 0x10ab40-0x10bee0. The members of the player,
// the canvas, the input and the interaction master are the script packages'. Members named
// unk_<offset> are not identified, and names marked invented are ours.
#ifndef VERSUS_ENGINE_VIEWPORT_CLASSES_H
#define VERSUS_ENGINE_VIEWPORT_CLASSES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/memory_allocator.h"
#include "../core/exec.h"
#include "../core/unknown.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_add_item.h"
#include "interactions.h"

enum { INDEX_NONE = -1 };

double appSeconds();
inline void *operator new(unsigned int, void *Mem) { return Mem; }

template <class T> inline void *operator new(unsigned int, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

class UClass;

extern UObject *GObjTransientPkg;

class UClass : public UObject {
public:
    BYTE unk_28[0x104 - 0x28];
    void (*ClassConstructor)(void *);
};

inline UObject *UObject::StaticConstructObject(UClass *InClass, UObject *InOuter, FName InName,
                                               DWORD SetFlags, UObject *Template,
                                               FOutputDevice *Error, UObject *SubobjectRoot)
{
    UObject *Result = StaticAllocateObject(InClass, InOuter, InName, SetFlags, Template, Error, 0,
                                           SubobjectRoot);
    if (Result)
        (*InClass->ClassConstructor)(Result);
    return Result;
}

class UPlayer;
class UViewport;

#include "../canvas/canvas.h"

// Turns keys into commands; only the slot the viewport calls is named.
class UInput : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void ReadInput(FLOAT DeltaSeconds, FOutputDevice &Ar);
};

// The driver's client, which owns the viewports.
class UClient : public UObject {
public:
    BYTE unk_28[0x2c - 0x28];
    TArray<UViewport *> Viewports;
    BYTE unk_38[0xa4 - 0x38];
    UInteractionMaster *InteractionMaster;  // +0xa4
};

class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    UPlayer() {}
    virtual ~UPlayer();
    virtual void ReadInput(FLOAT DeltaSeconds) = 0;
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    class AActor *Actor;                    // +0x30
    UInteraction *Console;
    DWORD unk_38;
    FLOAT WindowsMouseX, WindowsMouseY;
    INT CurrentNetSpeed;
    INT ConfiguredInternetSpeed;
    INT ConfiguredLanSpeed;
    BYTE SelectedCursor;                    // +0x50
    UInteractionMaster *InteractionMaster;
    TArrayNoInit<UInteraction *> LocalInteractions;
    UObject *GUIController;                 // +0x64
};

#pragma pack(push, 4)
class FRenderTarget {
public:
    virtual unsigned __int64 GetCacheId() = 0;
};

// The viewport as something to draw into. Name invented.
class FViewportRenderTarget : public FRenderTarget {
public:
    FViewportRenderTarget(UViewport *InViewport);
    virtual unsigned __int64 GetCacheId();

    UViewport *Viewport;
    unsigned __int64 CacheId;
};

// A 16-byte record of the viewport's array at +0x80; its use is not established.
struct FViewportRecord {
    DWORD unk_0, unk_4, unk_8, unk_c;
};

// Starts with room for four records. Name invented.
class FViewportRecords : public TArray<FViewportRecord> {
public:
    FViewportRecords();                     // 0x10bda0
};

class UViewport : public UPlayer {
public:
    UViewport();
    virtual ~UViewport();
    virtual void Destroy();
    virtual void ReadInput(FLOAT DeltaSeconds);
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
    virtual void VirtualSlot23();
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
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void UpdateInput(UBOOL bReset, FLOAT DeltaSeconds);

    UCanvas *Canvas;                        // +0x68
    UInput *Input;
    class URenderDevice *RenDev;
    BYTE unk_74;
    BYTE unk_78[0x80 - 0x78];
    FViewportRecords unk_80;
    BYTE unk_8c[0x94 - 0x8c];
    double unk_94;
    INT unk_9c;
    INT SizeX, SizeY;                       // +0xa0
    FLOAT unk_a8, unk_ac;
    BYTE unk_b0[0xb8 - 0xb0];
    INT ColorBytes;                         // +0xb8
    BYTE unk_bc[0xe0 - 0xbc];
    INT unk_e0;
    FViewportRenderTarget RenderTarget;     // +0xe4
    FVector unk_f4;
    FVector unk_100;
    INT unk_10c;
    INT unk_110;
    INT unk_114;
    FLOAT unk_118;
    INT unk_11c;
    FString unk_120;
    BYTE unk_12c[0x130 - 0x12c];
    double unk_130;
    BYTE unk_138[0x168 - 0x138];
    TArray<FName> unk_168;
    BYTE unk_174[0x18c - 0x174];
    INT unk_18c;
};
#pragma pack(pop)

typedef char UPlayer_size[sizeof(UPlayer) == 0x68 ? 1 : -1];
typedef char UViewport_size[sizeof(UViewport) == 0x190 ? 1 : -1];

#endif
