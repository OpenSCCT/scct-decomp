// procedural_texture_object.h -- a texture that a shader of its own draws while the game runs
#ifndef CAMPAIGN_MATERIALS_PROCEDURAL_TEXTURE_OBJECT_H
#define CAMPAIGN_MATERIALS_PROCEDURAL_TEXTURE_OBJECT_H

#include "texture_object.h"
#include "../engine/editor_globals.h"
#include "../render/render_textures.h"
#include "../render/render_interface.h"

class UProceduralTexture;

// One end of a line that is drawn into a procedural texture: 0x10 bytes. X and Y run from 0 to 1 over the texture, the
// meaning of the other two is not proved.
struct FProceduralLineVertex {
    FLOAT X;
    FLOAT Y;
    FLOAT unk_8;
    FLOAT unk_c;

    void Set(FLOAT InX, FLOAT InY, FLOAT InUnk8, FLOAT InUnkC)
    {
        X = InX;
        Y = InY;
        unk_8 = InUnk8;
        unk_c = InUnkC;
    }
};

// The edges of the texture that a line crosses. The names are invented.
enum EProceduralLineWrap {
    PLW_Left = 1,
    PLW_Right = 2,
    PLW_Top = 4,
    PLW_Bottom = 8,
};

// VIEW: part of the class behind FRenderInterface, to be joined with render_interface.h. The names are invented.
class FProceduralRenderInterface : public FRenderInterface {
public:
    virtual void VirtualSlot72() = 0;
    virtual void VirtualSlot73() = 0;
    virtual void VirtualSlot74() = 0;
    virtual void VirtualSlot75() = 0;
    virtual void VirtualSlot76() = 0;
    virtual void VirtualSlot77() = 0;
    virtual void VirtualSlot78() = 0;
    virtual void RestoreViewport(INT Width, INT Height) = 0;                                    // 79
    virtual void VirtualSlot80() = 0;
    virtual void VirtualSlot81() = 0;
    virtual void VirtualSlot82() = 0;
    virtual void VirtualSlot83() = 0;
    virtual void VirtualSlot84() = 0;
    virtual void VirtualSlot85() = 0;
    virtual void VirtualSlot86() = 0;
    virtual void VirtualSlot87() = 0;
    virtual void VirtualSlot88() = 0;
    virtual void VirtualSlot89() = 0;
    virtual void VirtualSlot90() = 0;
    virtual void VirtualSlot91() = 0;
    virtual void VirtualSlot92() = 0;
    virtual void VirtualSlot93() = 0;
    virtual void VirtualSlot94() = 0;
    virtual void VirtualSlot95() = 0;
    virtual void VirtualSlot96() = 0;
    virtual void VirtualSlot97() = 0;
    virtual void VirtualSlot98() = 0;
    virtual void VirtualSlot99() = 0;
    virtual void VirtualSlot100() = 0;
    virtual void VirtualSlot101() = 0;
    virtual void DrawProceduralLines(TArray<FProceduralLineVertex> &Vertices, INT Count, INT Option1,
                                     INT Option2) = 0;                                          // 102
    virtual void VirtualSlot103() = 0;
    virtual void SetProceduralTarget(UProceduralTexture *Texture) = 0;                          // 104
};

// Engine.ProceduralShader: 0x28 bytes. The names of its functions are invented.
class UProceduralShader : public UObject {
public:
    virtual void CollectStreamedTextures(TArray<UTexture *> &Textures);                         // 24
    virtual void CollectMaterials(TArray<UMaterial *> &Materials);                              // 25
    virtual void Prepare(INT Option1, INT Option2);                                             // 26
    virtual UBOOL Draw(FRenderInterface *RI, UProceduralTexture *Texture);                      // 27
};

// Engine.ProceduralTexture: 0x104 bytes. The members are those of the script class, the names of the functions from
// slot 70 on are invented.
class UProceduralTexture : public UTexture {
public:
    virtual void PostLoad();                                                        // 8: 0x7c1b0
    virtual void CollectStreamedTextures(TArray<UTexture *> &Textures);             // 28: 0x7abd0
    virtual void CollectMaterials(TArray<UMaterial *> &Materials);                  // 29: 0x7b4d0
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport, INT Option);     // 54: 0x77220
    virtual void DrawLines(FRenderInterface *RI, TArray<FProceduralLineVertex> &Vertices, INT Option1, INT Option2,
                           UBOOL bWrap);                                            // 70: 0x7ac00
    virtual void ClearTarget(FRenderInterface *RI);                                 // 71: 0x75d00
    virtual UBOOL Prepare(INT Option1, INT Option2);                                // 72: 0x746f0
    virtual UBOOL Draw(FRenderInterface *RI);                                       // 73: 0x75c70

    UBOOL BeginDraw(FRenderInterface *RI);                                          // 0x747d0

    // Gives the restored picture size back to the device and ends the drawing into the texture (0x748f0).
    void EndDraw(FRenderInterface *RI)
    {
        if (bActive) {
            if (GIsEditor)
                ((FProceduralRenderInterface *)RI)->RestoreViewport(ViewportWidth, ViewportHeight);
            LastCachedFrame--;
            bActive = 0;
        }
    }

    FColor ClearColor;                              // 0xe4
    INT TexUSize;                                   // 0xe8
    INT TexVSize;                                   // 0xec
    UProceduralShader *Shader;                      // 0xf0
    FAuxRenderTarget *ProceduralRenderInterface;    // 0xf4
    DWORD bActive : 1;                              // 0xf8
    INT ViewportWidth;                              // 0xfc
    INT ViewportHeight;                             // 0x100
};

#endif // CAMPAIGN_MATERIALS_PROCEDURAL_TEXTURE_OBJECT_H
