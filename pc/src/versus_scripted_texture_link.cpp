// versus_scripted_texture_link.cpp -- callees of UScriptedTexture::Get, as link context
//
// The link derives the registers a function takes its arguments in from its body.
#include "versus_scripted_texture.h"

extern QWORD GCacheIdCounter;

// FScriptedTextureTarget::FScriptedTextureTarget, 0xe62f0
__declspec(noinline) FScriptedTextureTarget::FScriptedTextureTarget(UScriptedTexture *InTexture)
    : Texture(InTexture)
{
    CacheId = GCacheIdCounter++ * 0x100 + 0xe0;
}

// AScriptedTextureClient::eventRenderTexture, 0xe7030
__declspec(noinline) void AScriptedTextureClient::eventRenderTexture(UScriptedTexture *Texture)
{
    struct {
        UScriptedTexture *Texture;
    } Parms;
    Parms.Texture = Texture;
    ProcessEvent(FindFunctionChecked(NAME_RenderTexture, 0), &Parms, 0);
}

// FCanvasUtil::DrawString, 0x112420: a character after an ampersand is drawn, then underlined
__declspec(noinline) INT FCanvasUtil::DrawString(INT StartX, INT StartY, const TCHAR *Text,
                                                 UFont *Font, FColor Color)
{
    INT   LineX = 0;
    UBOOL bUnderline = 0;
    INT   UnderlineWidth = 0;
    for (INT i = 0; Text[i]; i++) {
        UBOOL bUnderlineNext = 0;
        INT   Ch = Font->RemapChar(bUnderline ? '_' : Text[i]);
        if (Text[i] == '&') {
            if (!Text[i + 1])
                break;
            if (Text[i + 1] != Text[i]) {
                bUnderlineNext = 1;
                Ch = Font->RemapChar(Text[i + 1]);
            }
        }
        if (Ch < Font->Characters.Num()) {
            FFontCharacter &Char = Font->Characters(Ch);
            UMaterial *Page = Char.TextureIndex < Font->Textures.Num()
                                  ? Font->Textures(Char.TextureIndex) : 0;
            if (Page) {
                INT Width = bUnderline && UnderlineWidth < Char.USize ? UnderlineWidth : Char.USize;
                INT X = StartX + LineX;
                DrawTile(X, StartY, X + Width, StartY + Char.VSize, Char.StartU, Char.StartV,
                         Char.StartU + Width, Char.StartV + Char.VSize, 0.f, Page, Color);
                if (bUnderlineNext)
                    UnderlineWidth = Char.USize;
                else
                    LineX += bUnderline ? UnderlineWidth : Width;
                bUnderline = bUnderlineNext;
            }
        }
    }
    return LineX;
}
