// scripted_texture_get.cpp -- when a scripted texture is drawn, and what without a script
#include "scripted_texture.h"

// The engine tags what a plain new allocates with L"new".
inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }

// Finds a loaded object by the names of its package, its group and itself.
template <class T>
__forceinline T *FindObject(UObject *Outer, FName Package, FName Group, FName Name,
                            UBOOL ExactClass = 0)
{
    return (T *)UObject::StaticFindObject(&T::PrivateStaticClass, Outer, Package, Group, Name,
                                          ExactClass);
}

// UScriptedTexture::PostEditChange takes over a new size and asks for the texture to be drawn
void UScriptedTexture::PostEditChange()
{
    USize = UClamp;
    VSize = VClamp;
    Revision++;
}

// UScriptedTexture::Get draws the texture again if it was asked for or was dropped from the card
UBitmapMaterial *UScriptedTexture::Get(DOUBLE Time, UViewport *Viewport)
{
    if (!RenderTarget)
        RenderTarget = new FScriptedTextureTarget(this);
    if (!Viewport->RenDev->ResourceCached(RenderTarget->CacheId))
        Revision++;
    if (Revision != OldRevision && USize > 0 && VSize > 0) {
        RenderViewport = Viewport;
        OldRevision = Revision;
        Viewport->RI->PushState();
        Viewport->RI->SetRenderTarget(RenderTarget);
        Viewport->RI->Clear(1, FColor(0, 0, 0, 0), 1, 1.f, 1, 0);
        if (Client) {
            Client->eventRenderTexture(this);
        } else {
            FCanvasUtil Canvas(RenderTarget, RenderViewport->RI);
            Canvas.DrawTile(0.f, 0.f, USize, VSize, 0.f, 0.f, DefaultMaterial->MaterialUSize(),
                            DefaultMaterial->MaterialVSize(), 0.f, DefaultMaterial,
                            FColor(128, 128, 128, 128));
            UFont *Font = FindObject<UFont>((UObject *)ANY_PACKAGE, NAME_None, NAME_None,
                                            NAME_GUIDefaultFont);
            INT Width = Canvas.DrawString(0, 0, L"Detached client", Font, FColor(0, 0, 0, 0));
            Canvas.DrawString(USize * 0.5f - Width * 0.5f, VSize * 0.5f - 8.f, L"Detached client",
                              Font, FColor(0, 0, 0));
        }
        Viewport->RI->PopState();
        RenderViewport = 0;
    }
    return this;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_ScriptedTexture(void *Mem)
{
    Escape(::new ((const TCHAR *)Mem) UScriptedTexture);
    Escape(&GMalloc);
}
