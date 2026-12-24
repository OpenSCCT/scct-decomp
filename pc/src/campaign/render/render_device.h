// render_device.h -- URenderDevice, the interface of the engine to a render device
//
// The functions are named after what the Direct3D device does with them; the names are invented unless a
// comment names a source.
#ifndef CAMPAIGN_RENDER_RENDER_DEVICE_H
#define CAMPAIGN_RENDER_RENDER_DEVICE_H

#include "../core/containers.h"
#include "../materials/textures.h"
#include "../object/subsystem.h"

class FD3DIndexBuffer;
class FD3DResource;
class FD3DVertexStream;
class FIndexBuffer;
class FVertexStream;
class FRenderInterface;
class FRenderTarget;
class UCanvas;
class UViewport;

class URenderDevice : public USubsystem {
public:
    virtual UBOOL Init();                                                    // 25
    virtual UBOOL SetRes(UViewport *Viewport, INT NewX, INT NewY, UBOOL Fullscreen, INT ColorBytes); // 26
    virtual void Exit();                                                     // 27
    virtual void CloseViewport(UViewport *Viewport);                         // 28
    virtual void VirtualSlot29();                                            // 29
    virtual void Flush(UViewport *Viewport);                                 // 30
    virtual void SetGamma(UViewport *Viewport, INT unused_1, INT unused_2);  // 31
    virtual void RestoreGamma();                                             // 32
    virtual void UpdateGamma(UViewport *Viewport);                           // 33
    virtual void SaveSettings();                                             // 34
    virtual bool VirtualSlot35();                                            // 35
    virtual bool VirtualSlot36();                                           // 36
    virtual UBOOL SupportsShaderModel3();                                    // 37
    virtual bool VirtualSlot38();                                           // 38
    virtual bool VirtualSlot39();                                           // 39
    virtual UBOOL VirtualSlot40();                                           // 40
    virtual UBOOL VirtualSlot41();                                           // 41
    virtual void SetHWShadowMapping(bool Enable);                            // 42
    virtual void SetVSync(bool Enable);                                      // 43
    virtual UBOOL GetHWShadowMapping();                                      // 44
    virtual UBOOL GetVSync();                                                // 45
    virtual void VirtualSlot46(bool Value);                                  // 46
    virtual void ToggleShaderLevel();                                        // 47
    virtual void VirtualSlot48();                                            // 48
    virtual void VirtualSlot49();                                            // 49
    virtual void VirtualSlot50();                                            // 50
    virtual void VirtualSlot51();                                            // 51
    virtual void VirtualSlot52();                                            // 52
    virtual void VirtualSlot53();                                            // 53
    virtual void VirtualSlot54();                                            // 54
    virtual void VirtualSlot55();                                            // 55
    virtual bool VirtualSlot56();                                            // 56
    virtual void VirtualSlot57();                                            // 57
    virtual FRenderInterface *Lock(UViewport *Viewport, BYTE *HitData, INT *HitSize); // 58
    virtual void Unlock(FRenderInterface *RI);                                // 59
    virtual void Present(UViewport *Viewport, UBOOL Wait);                   // 60
    virtual void FlushAllResources();                                        // 61
    virtual void ReadPixels(UViewport *Viewport, FColor *Pixels);                           // 62
    virtual FString VirtualSlot63(INT, INT, INT &Size);                      // 63
    virtual INT VirtualSlot64();                                            // 64
    virtual bool ShowScreen(const TCHAR *Filename, INT, INT, INT);                          // 65
    virtual void OpenVideo(UCanvas *Canvas, const ANSICHAR *FileName, INT Option1, INT Option2, INT Option3, INT Option4); // 66
    virtual void CloseVideo(UCanvas *Canvas);                                // 67
    virtual void GotoVideoFrame(UCanvas *Canvas, INT Frame);                 // 68
    virtual void DrawVideo(UCanvas *Canvas, INT);                                    // 69
    virtual void StartVideo(UCanvas *Canvas, INT PosX, INT PosY, UBOOL Centered); // 70
    virtual void StopVideo(UCanvas *Canvas, INT unused_1);                   // 71
    virtual void VirtualSlot72(INT);                                         // 72
    virtual void DrawQuad(FLOAT X0, FLOAT Y0, FLOAT X1, FLOAT Y1, FLOAT U0, FLOAT V0, FLOAT U1, FLOAT V1, FLOAT R,
                          FLOAT G, FLOAT B); // 73
    virtual void GetDisplayModes(TArray<FString> &Names);                    // 74
    virtual void SetShaderLevel(INT Level);                                  // 75
    virtual void GetMultiSampleNames(TArray<FString> &Names);                // 76
    virtual void SetMultiSampleMode(INT Index);                              // 77
    virtual void VirtualSlot78(bool Value);                                  // 78
    virtual void SetAnisotropy(DWORD Level);                                 // 79
    virtual DWORD GetMaxAnisotropy();                                        // 80
    virtual void VirtualSlot81(INT, INT);                                    // 81
    virtual void VirtualSlot82(bool Value);                                  // 82
    virtual INT VirtualSlot83();                                             // 83
    virtual INT VirtualSlot84();                                             // 84
    virtual INT GetVideoMemory();                                            // 85
    virtual UBOOL VirtualSlot86();                                           // 86
    virtual void VirtualSlot87(bool Value);                                  // 87
    virtual void VirtualSlot88(bool Value);                                  // 88
    virtual void VirtualSlot89(bool Value);                                  // 89
    virtual void VirtualSlot90(bool Value);                                  // 90
    virtual bool VirtualSlot91();                                            // 91
    virtual UBOOL SupportsTextureFormat(ETextureFormat Format);              // 92
    virtual bool IsVideoVisible();                                           // 93

    bool unk_2c;                // 0x2c
    BYTE unk_30[0x4];
    FString Description;        // 0x34
    INT DescFlags;              // 0x40
    BYTE unk_44[0x4];
    UBOOL unk_48;               // 0x48, set when the device draws on the whole screen only, a guess
    BYTE unk_4c[0x58 - 0x4c];
    UBOOL IsPrecaching;         // 0x58
    BYTE unk_5c[0x64 - 0x5c];
    UBOOL ForceSetRes;          // 0x64
    BYTE unk_68[0xa8 - 0x68];
    FD3DResource *ResourceList; // 0xa8

    DECLARE_LAZY_CLASS_IN(URenderDevice, L"Engine")
};

#endif // CAMPAIGN_RENDER_RENDER_DEVICE_H
