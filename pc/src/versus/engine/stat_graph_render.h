// stat_graph_render.h -- the canvas, viewport and materials the statistics graph draws with
//
// Each class holds only the members the graph touches; its other bytes are named by offset.
#ifndef VERSUS_ENGINE_STAT_GRAPH_RENDER_H
#define VERSUS_ENGINE_STAT_GRAPH_RENDER_H

#include "stat_graph.h"
#include "../core/name.h"
#include "../core/timing.h"
#include "../core/output_device.h"
#include "engine_globals.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../materials/material.h"
#include "../object/uclass.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcsstr(const TCHAR *Text, const TCHAR *Find);
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

class FOutputDevice;


__forceinline UObject *ConstructObject(UClass *Type, UObject *Outer, FName Name = NAME_None,
                                DWORD Flags = 0, UObject *Template = 0,
                                FOutputDevice *Error = GError, UObject *SubobjectRoot = 0)
{
    UObject *Object = UObject::StaticAllocateObject(Type, Outer, Name, Flags, Template, Error, 0,
                                                    SubobjectRoot);
    if (Object)
        Type->ClassConstructor(Object);
    return Object;
}

class UGlobalTempObjects {
public:
    void AddReference(UObject **Ref);

    BYTE unk_00[0x28];
    TArray<UObject **> GlobalObjectPtrs;
};

class UConstantColor : public UMaterial {
public:
    static UClass PrivateStaticClass;

    FColor Color;
};

enum { FB_Modulate = 1 };

class UFinalBlend : public UMaterial {
public:
    static UClass PrivateStaticClass;

    UMaterial *Material;
    BYTE FrameBufferBlending;
};

class UFont;

#include "../canvas/canvas.h"
#include "../render/render_streams.h"
#include "../materials/base_texture.h"
#include "../canvas/canvas_util.h"

// Starts a drawing area with the pen in its corner. The name is that of the script function.
inline void UCanvas::SetClip(INT X, INT Y, INT XL, INT YL)
{
    CurX = 0.f;
    CurY = 0.f;
    OrgX = (FLOAT)X;
    OrgY = (FLOAT)Y;
    ClipX = (FLOAT)XL;
    ClipY = (FLOAT)YL;
}

#include "../render/render_targets.h"

class UViewport : public UObject {
public:
    BYTE unk_28[0x68 - 0x28];
    UCanvas *Canvas;
    BYTE unk_6c[0xa0 - 0x6c];
    INT SizeX, SizeY;
    BYTE unk_a8[0xe4 - 0xa8];
    FViewportRenderTarget RenderTarget;
};

#include "stats_data.h"

#endif // VERSUS_STAT_GRAPH_RENDER_H
