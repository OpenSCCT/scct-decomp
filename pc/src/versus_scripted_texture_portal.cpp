// versus_scripted_texture_portal.cpp -- the script native that draws a view of the level into a
// scripted texture
#include "versus_scripted_texture_math.h"
#include "versus_pawn_action_events.h"
#include "versus_scene_level_types.h"
#include "versus_canvas.h"
#include "versus_viewport_types.h"
#include "versus_scene_node_types.h"
#include "versus_canvas_util.h"
#include "versus_canvas_materials.h"
#include "versus_solid_color_texture.h"
#include "versus_global_temp_objects.h"
#include "versus_core_output_device.h"

#include "versus_object_factory.h"
extern UObject *GObjTransientPkg;
extern UGlobalTempObjects *GGlobalTempObjects;

typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];       // indexed by bytecode token

inline void FFrame::Step(UObject *Context, void *const Result)
{
    INT B = *Code++;
    (Context->*GNatives[B])(*this, Result);
}

#define P_GET_INT(Name) INT Name = 0; Stack.Step(Stack.Object, &Name)
#define P_GET_INT_OPTX(Name, Default) INT Name = Default; Stack.Step(Stack.Object, &Name)
#define P_GET_UBOOL_OPTX(Name, Default) UBOOL Name = Default; Stack.Step(Stack.Object, &Name)
#define P_GET_OBJECT(Type, Name) Type *Name = 0; Stack.Step(Stack.Object, &Name)
#define P_GET_STRUCT(Type, Name) Type Name; Stack.Step(Stack.Object, &Name)
#define P_FINISH Stack.Code++

class UScriptedTexture : public UBitmapMaterial {
public:
    FRenderTarget *RenderTarget;                            // 0x64
    UViewport *RenderViewport;                              // 0x68, set while the texture is drawn

    void execDrawPortal(FFrame &Stack, void *const Result);
};

// The scene a scripted texture shows. Its vtable is 0x10c04304; the name is invented.
class FPortalSceneNode : public FCameraSceneNode {
public:
    FPortalSceneNode(UViewport *InViewport, FRenderTarget *InTarget, AActor *CameraActor,
                     FVector Location, FRotator Rotation, FLOAT FOV)
        : FCameraSceneNode(InViewport, InTarget, CameraActor, Location, Rotation, FOV)
    {
    }
};

enum { FB_Invisible = 7 };                  // of UFinalBlend::FrameBufferBlending

// Static pointers of execDrawPortal in the original. They are named here because the build binds
// public symbols only.
extern UProxyBitmapMaterial *PortalProxy;   // 0x10ccad74, invented name
extern UFinalBlend *PortalBlend;            // 0x10ccad70, invented name

// UScriptedTexture::execDrawPortal, 0xe6bf0: draws what an actor at the given place sees into a
// rectangle of the texture. The rectangle is first filled with a material that writes depth only.
// ClearZ is read from the script but never used.
void UScriptedTexture::execDrawPortal(FFrame &Stack, void *const Result)
{
    P_GET_INT(X);
    P_GET_INT(Y);
    P_GET_INT(Width);
    P_GET_INT(Height);
    P_GET_OBJECT(AActor, CamActor);
    P_GET_STRUCT(FVector, CamLocation);
    P_GET_STRUCT(FRotator, CamRotation);
    P_GET_INT_OPTX(FOV, 90);
    P_GET_UBOOL_OPTX(ClearZ, 1);
    P_FINISH;

    RenderViewport->RI->PushState();
    FLOAT SavedFOV = RenderViewport->Actor->FovAngle;
    RenderViewport->Actor->FovAngle = FOV;

    if (!PortalProxy) {
        PortalProxy = static_cast<UProxyBitmapMaterial *>(
            ConstructObject(&UProxyBitmapMaterial::PrivateStaticClass, GObjTransientPkg));
        GGlobalTempObjects->AddReference((UObject **)&PortalProxy);
        static FSolidColorTexture Texture(FColor(0, 0, 0));
        PortalProxy->SetTextureInterface(&Texture);
    }
    if (!PortalBlend) {
        PortalBlend = static_cast<UFinalBlend *>(
            ConstructObject(&UFinalBlend::PrivateStaticClass, GObjTransientPkg));
        GGlobalTempObjects->AddReference((UObject **)&PortalBlend);
        PortalBlend->Material = PortalProxy;
        PortalBlend->FrameBufferBlending = FB_Invisible;
        PortalBlend->ZWrite = 1;
        PortalBlend->ZTest = 0;
    }
    FCanvasUtil(RenderTarget, RenderViewport->RI)
        .DrawTile(X, Y, X + Width, Y + Height, 0.f, 0.f, 0.f, 0.f, 1.f, PortalBlend,
                  FColor(0, 0, 0));
    RenderViewport->RI->SetViewport(X, Y, Width, Height);

    FPortalSceneNode SceneNode(RenderViewport, RenderTarget, CamActor, CamLocation, CamRotation,
                               FOV);
    SceneNode.Render(RenderViewport->RI, 1);

    RenderViewport->Actor->FovAngle = SavedFOV;
    RenderViewport->RI->PopState();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_DrawPortal(UScriptedTexture *Texture, FFrame &Stack)
{
    Escape(&GNatives);
    void (UScriptedTexture::*Function)(FFrame &, void *const) = &UScriptedTexture::execDrawPortal;
    Escape(&Function);
    (Texture->*Function)(Stack, 0);
}
