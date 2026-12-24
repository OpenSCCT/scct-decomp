// client.h -- UClient, the owner of the viewports, and the settings of the display
//
// The configured members are named, placed and grouped by UClient::StaticConstructor (0x147700);
// the slots are those of the Windows client's table at 0x1112fbd8. UClient is not a script class.
#ifndef CAMPAIGN_ENGINE_CLIENT_H
#define CAMPAIGN_ENGINE_CLIENT_H

#include "../core/containers.h"
#include "../core/output_device.h"
#include "../object/class.h"

class UEngine;
class UViewport;

// The four entries of the enumeration "Details" that StaticConstructor makes. The names of the
// constants are invented.
enum EDetail {
    DETAIL_High,
    DETAIL_Medium,
    DETAIL_Low,
    DETAIL_UltraLow
};

// Engine.Client: 0xd0 bytes, 49 virtual functions
class UClient : public UObject {
public:
    UClient();
    virtual void PostEditChange();                      // 0x147340, limits Brightness and Gamma
    virtual void Init(UEngine *InEngine);               // slot 24
    virtual void Flush(UBOOL bAllowPrecache);           // slot 25, 0x147510
    virtual void UpdateGamma();                         // slot 26, 0x147550
    virtual void RestoreGamma();                        // slot 27, 0x147590
    virtual void ShowViewportWindows(DWORD ShowFlags, INT DoShow) = 0;      // slot 28
    virtual void EnableViewportWindows(DWORD ShowFlags, INT DoEnable) = 0;  // slot 29
    virtual void Tick() = 0;                            // slot 30
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);                // slot 31, 0x1473c0
    virtual UViewport *NewViewport(const FName Name) = 0;                   // slot 32
    virtual void MakeCurrent(UViewport *NewViewport) = 0;                   // slot 33
    virtual UViewport *GetCurrentViewport() = 0;        // slot 34, the name is invented
    virtual void VirtualSlot35() = 0;                   // 35 to 45 forward to the object at 0xd4 of
    virtual void VirtualSlot36() = 0;                   // the Windows client
    virtual void VirtualSlot37() = 0;
    virtual UBOOL VirtualSlot38() = 0;
    virtual void VirtualSlot39(INT New) = 0;
    virtual void VirtualSlot40() = 0;
    virtual void VirtualSlot41() = 0;
    virtual void VirtualSlot42() = 0;
    virtual void VirtualSlot43() = 0;
    virtual void VirtualSlot44() = 0;
    virtual void VirtualSlot45() = 0;
    virtual UBOOL VirtualSlot46() = 0;
    virtual UBOOL VirtualSlot47() = 0;
    virtual UBOOL VirtualSlot48() = 0;

    void StaticConstructor();                           // 0x147700

    UEngine            *Engine;                 // 0x28
    TArray<UViewport *> Viewports;              // 0x2c
    UBOOL               CaptureMouse;           // 0x38
    UBOOL               ScreenFlashes;          // 0x3c
    UBOOL               NoLighting;             // 0x40
    UBOOL               Decals;                 // 0x44
    UBOOL               NoDynamicLights;        // 0x48
    UBOOL               NoFractalAnim;          // 0x4c
    INT                 WindowedViewportX;      // 0x50
    INT                 WindowedViewportY;      // 0x54
    INT                 FullscreenViewportX;    // 0x58
    INT                 FullscreenViewportY;    // 0x5c
    FLOAT               Brightness;             // 0x60
    FLOAT               Contrast;               // 0x64
    FLOAT               Gamma;                  // 0x68
    FLOAT               MipFactor;              // 0x6c
    BYTE                unk_70[0x4];
    EDetail             TextureDetail;          // 0x74
    EDetail             SkinDetail;             // 0x78
    BYTE                unk_7c[0x14];
    FLOAT               MinDesiredFrameRate;    // 0x90
    UViewport          *CurrentViewport;        // 0x94, set by MakeCurrent; the name is invented
    BYTE                unk_98[0x8];
    INT                 Specular;               // 0xa0
    INT                 Trilinear;              // 0xa4
    INT                 AntiAliasing;           // 0xa8
    INT                 Anisotropy;             // 0xac
    INT                 ShaderModel;            // 0xb0
    INT                 ShadowQuality;          // 0xb4
    INT                 HiResTextures;          // 0xb8
    INT                 HDR;                    // 0xbc
    INT                 HQSoftShadows;          // 0xc0
    INT                 ParallaxMapping;        // 0xc4
    INT                 ToneMapping;            // 0xc8
    BYTE                unk_cc[0x4];

    DECLARE_LAZY_CLASS_IN(UClient, L"Engine")
};

#endif // CAMPAIGN_ENGINE_CLIENT_H
