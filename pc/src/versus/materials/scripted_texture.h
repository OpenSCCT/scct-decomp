// scripted_texture.h -- a texture that script code draws, with what it is drawn through
//
// UScriptedTexture and its script natives are named by the binary. The names of the render
// target class, of the members and of the render interface's slots follow their roles.
#ifndef VERSUS_MATERIALS_SCRIPTED_TEXTURE_H
#define VERSUS_MATERIALS_SCRIPTED_TEXTURE_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../canvas/font.h"
#include "../canvas/character_map_find.h"
#include "material.h"
#include "../core/qword.h"
#include "../render/render_targets.h"
#include "../canvas/canvas_util.h"
#include "../object/uclass.h"

#define SLOT(n) virtual void VirtualSlot##n();

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void operator delete(void *Object) { GMalloc->Free(Object); }
inline void operator delete(void *Object, const TCHAR *) { GMalloc->Free(Object); }

class UFunction;
class UViewport;
class FVertexStream;

enum { ANY_PACKAGE = -1 };

class UBitmapMaterial : public UMaterial {
public:
    SLOT(35)
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport);

    INT  USize, VSize;                          // 0x4c
    INT  UClamp, VClamp;                        // 0x54
    BYTE unk_5c[0x8];
};

class FRenderInterface {
public:
    virtual void PushState();
    virtual void PopState();
    virtual void SetRenderTarget(FRenderTarget *Target);
    SLOT(3)
    virtual void Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth, UBOOL UseStencil,
                       DWORD Stencil);
};

class URenderDevice : public UObject {
public:
    SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31)
    virtual UBOOL ResourceCached(QWORD CacheId);
};

class UViewport : public UObject {
public:
    BYTE              unk_28[0x48];
    URenderDevice    *RenDev;                   // 0x70
    BYTE              unk_74[0x140 - 0x74];
    FRenderInterface *RI;                       // 0x140
};

class UScriptedTexture;

#pragma pack(push, 4)

#pragma pack(pop)

// The script object that draws the texture.
class AScriptedTextureClient : public UObject {
public:
    void eventRenderTexture(UScriptedTexture *Texture);
};

class UScriptedTexture : public UBitmapMaterial {
public:
    virtual void PostEditChange();
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport);

    FScriptedTextureTarget *RenderTarget;       // 0x64
    UViewport              *RenderViewport;     // 0x68, set while the texture is drawn
    AScriptedTextureClient *Client;             // 0x6c
    INT                     Revision;           // 0x70
    INT                     OldRevision;        // 0x74, the revision last drawn
};

#endif
