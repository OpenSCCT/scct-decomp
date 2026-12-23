// Work item 0320: UWindowsViewport methods (RVA 0x10aaa0-0x10aee3).
// Names follow Unreal Engine 2 (UWindowsViewport vtable slots 10 and 37);
// fields without evidence for a name keep their offset.
#include "../render/render_device.h"
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../core/core_globals.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_remove.h"
#include "../sound/audio_subsystem.h"

double appSeconds();

class UOwnedObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual ~UOwnedObject();
};

class UEngine
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void NotifyViewport(class UViewport *Viewport, INT Code, INT A, INT B);
    BYTE unk_4[0x30];
    UAudioSubsystem *Audio; // 0x34
    URenderDevice *GRenDev; // 0x38
};

class UClient
{
public:
    BYTE unk_0[0x28];
    UEngine *Engine;               // 0x28
};

class APlayerController
{
public:
    BYTE unk_0[0x1a4];
    class ULevel *XLevel;   // 0x1a4
    BYTE unk_1a8[0x4a4 - 0x1a8];
    UObject *Player;        // 0x4a4
};

void __stdcall DestroyActor(ULevel *Level, APlayerController *Actor, INT bNetForce);

// TArray::RemoveItem
template<class T> __declspec(noinline) INT TArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            Remove(Index--);
    return OriginalNum - ArrayNum;
}

class UViewport : public UObject
{
public:
};

class UWindowsViewport : public UViewport
{
public:
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual INT SetField_c8(INT NewMode);
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void CloseWindow();

    void Serialize(FArchive &Ar);
    void Destroy();
    UBOOL Lock(BYTE *HitData, INT *HitSize);

    BYTE unk_28[0x30 - 0x28];
    APlayerController *Actor;           // 0x30
    UOwnedObject *Console;              // 0x34
    BYTE unk_38[0x68 - 0x38];
    UOwnedObject *Canvas;               // 0x68
    UOwnedObject *Input;                // 0x6c
    URenderDevice *RenDev;              // 0x70
    BYTE unk_74[0x8c - 0x74];
    UObject *unk_8c;                    // 0x8c
    BYTE unk_90[0xbc - 0x90];
    INT LockCount;                      // 0xbc
    BYTE unk_c0[0xc8 - 0xc0];
    INT Field_c8;                       // 0xc8
    BYTE unk_cc[0x130 - 0xcc];
    DOUBLE LastLockTime;                // 0x130
    BYTE unk_138[0x140 - 0x138];
    FRenderInterface *RenderInterface;  // 0x140, returned by the render device's Lock
    BYTE unk_144[0x148 - 0x144];
    BYTE bLocked;                       // 0x148
    BYTE unk_149[0x154 - 0x149];
    INT bHitTesting;                    // 0x154
};

// UWindowsViewport::Serialize
void UWindowsViewport::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << (UObject *&)Console;
    Ar << unk_8c;
    Ar << (UObject *&)Canvas << (UObject *&)RenDev << (UObject *&)Input;
}

// UWindowsViewport::SetField_c8
INT UWindowsViewport::SetField_c8(INT NewMode)
{
    INT OldMode = Field_c8;
    Field_c8 = NewMode;
    if (GIsRunning)
    {
        if (NewMode)
        {
            if (!OldMode)
                ((UClient *)Outer)->Engine->NotifyViewport(this, 8, 0, 0);
        }
        else if (OldMode)
            ((UClient *)Outer)->Engine->NotifyViewport(this, 0x10, 0, 0);
    }
    return OldMode;
}

class UClientViewports
{
public:
    BYTE unk_0[0x2c];
    TArray<UViewport *> Viewports; // 0x2c
};

// UWindowsViewport::Destroy
void UWindowsViewport::Destroy()
{
    UAudioSubsystem *Audio = ((UClient *)Outer)->Engine->Audio;
    if (Audio && Audio->GetViewport() == this)
        ((UClient *)Outer)->Engine->Audio->SetViewport(0);
    CloseWindow();
    delete Input;
    delete Console;
    delete Canvas;
    Canvas = 0;
    if (RenDev)
    {
        RenDev->UnSetRes(this);
        if (RenDev != ((UClient *)Outer)->Engine->GRenDev)
            delete RenDev;
        RenDev = 0;
    }
    UViewport *Viewport = this;
    ((UClientViewports *)Outer)->Viewports.RemoveItem(Viewport);
    if (GIsRunning && Actor)
    {
        ULevel *Level = Actor->XLevel;
        Actor->Player = 0;
        DestroyActor(Level, Actor, 1);
        Actor = 0;
    }
    UObject::Destroy();
}

// UWindowsViewport::Lock
UBOOL UWindowsViewport::Lock(BYTE *HitData, INT *HitSize)
{
    LastLockTime = appSeconds();
    bHitTesting = HitData != 0;
    LockCount++;
    RenderInterface = RenDev->Lock(this, HitData, HitSize);
    bLocked = 1;
    return RenderInterface != 0;
}

// Scaffolding for the link, not part of the unit:
void Escape(void *);
void Driver_10adb0() { UWindowsViewport V; Escape(&V); V.Destroy(); }
