// versus_magma_font.h -- the engine's font for the Magma library
//
// Class and member names are invented; they follow their roles.
#ifndef VERSUS_MAGMA_FONT_H
#define VERSUS_MAGMA_FONT_H

#include "versus_mgm_fonts.h"

class APlayerController;
class FArchive;
class UTexture;

// Its pages are engine textures. A backslash in a text names an icon, or a control whose key is
// written there. 0x47c bytes; vtable at VA 0x10c03268.
class FMagmaFont : public MgmFont {
public:
    FMagmaFont() : Textures(0) {}
    virtual ~FMagmaFont();
    virtual void DrawText(const TCHAR *Text, INT X, INT Y, const MgmTextStyle &Style,
        FLOAT SpaceWidth, INT Length, bool bShadow);
    virtual void Prepare(TCHAR *Text);
    virtual bool LoadPages(const char *Folder, MgmPackage *Package);
    virtual UBOOL FindIcon(TCHAR Code, INT &U, INT &V, FLOAT &XL, FLOAT &YL);
    virtual INT FindKeyForBinding(const TCHAR *Binding, APlayerController *PC);

    void SerializeTextures(FArchive &Ar);

    UTexture **Textures;                        // 0x478
};

#endif
