// versus_windows_viewport_exec.h -- the types the viewport's console commands use
//
// Offsets and virtual slots are those of versus_windows_viewport.h, which has the whole classes;
// this header adds the logging functions of the output device. Slots that nothing here calls keep
// their numbers. The names of the four graphics calls of the render device are invented from the
// commands that make them, and so is GChatCommandsOnly.
#ifndef VERSUS_WINDOWS_VIEWPORT_EXEC_H
#define VERSUS_WINDOWS_VIEWPORT_EXEC_H

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef char ANSICHAR;

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *Text, TCHAR Find);
__declspec(dllimport) int __cdecl _wtoi(const TCHAR *Text);
}

class UClass;
class UViewport;

class FString {
public:
    FString(const ANSICHAR *In);
    ~FString();

    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
};

enum EName { NAME_Log = 588 };

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual void Flush();

    void Log(const TCHAR *Text);
    void Log(const FString &Text);
    void Logf(const TCHAR *Format, ...);
};

class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();

    BYTE unk_4[0x18 - 0x4];
    UObject *Outer;
    BYTE unk_1c[0x24 - 0x1c];
    UClass *Class;

    UClass *GetClass() const { return Class; }
    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Text = 0) const;
    void __stdcall SaveConfig(DWORD Flags = 0x4000, const TCHAR *Filename = 0, UBOOL unk = 1);
};

class UClass : public UObject {
};

class URenderDevice : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void SetGraphicQuality(UViewport *Viewport, INT Quality);
    virtual void SetGraphicPostQuality(UViewport *Viewport, INT Quality);
    virtual INT GetMaxQuality(UViewport *Viewport);
    virtual INT GetMaxResolution(UViewport *Viewport);
    virtual UBOOL SetRes(UViewport *Viewport, INT NewX, INT NewY, UBOOL bFullscreen, INT ColorBytes,
        UBOOL bSaveSize);
};

// The client that owns the viewport, with the sizes it saves for its window and the full screen.
class UClient : public UObject {
public:
    BYTE unk_28[0x5c - 0x28];
    INT WindowedViewportX;
    INT WindowedViewportY;
    BYTE unk_64[0x68 - 0x64];
    INT FullscreenViewportX;
    INT FullscreenViewportY;
};

class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    virtual void VirtualSlot22();

    BYTE unk_30[0x68 - 0x30];
};

class UViewport : public UPlayer {
public:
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
    virtual UBOOL VirtualSlot38();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    BYTE unk_68[0x70 - 0x68];
    URenderDevice *RenDev;
    BYTE unk_74[0xa0 - 0x74];
    INT SizeX;
    INT SizeY;
    BYTE unk_a8[0xb8 - 0xa8];
    INT ColorBytes;
    BYTE unk_bc[0xdc - 0xbc];
    UBOOL bFullscreenOnly;
    BYTE unk_e0[0x190 - 0xe0];
};

class UWindowsViewport : public UViewport {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    BYTE unk_190[0x1a0 - 0x190];
    INT HoldCount;
    DWORD BlitFlags;

    void SetDisplaySize();
    void ToggleFullscreen();
    UClient *GetOuterUClient() const { return (UClient *)Outer; }
};

extern UBOOL GChatCommandsOnly;         // 0x10c922e8

// Four separate empty texts, L"" in zero-filled data.
extern const TCHAR NoHeightText[], NoColorDepthText[];
extern const TCHAR NoTemporaryHeightText[], NoTemporaryColorDepthText[];

UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL __stdcall UnkFunc_10b0f530(void *unk_0, const TCHAR *Cmd);

#endif // VERSUS_WINDOWS_VIEWPORT_EXEC_H
