// versus_magma_font_factory.cpp -- the factory that makes the Magma menu library's fonts
//
// Class names are invented and follow versus_magma_objects.cpp. A Magma object takes its memory
// from the game's allocator through the operators of its base class.
#include "versus_build.h"
#include "versus_malloc.h"

extern const TCHAR GMagmaAllocTag[];

class MagmaObject {
public:
    static void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, GMagmaAllocTag); }
    static void operator delete(void *Ptr) { GMalloc->Free(Ptr); }
};

// The library's font. Its constructor is at 0x2a3140.
class MagmaFontBase : public MagmaObject {
public:
    MagmaFontBase();
    virtual ~MagmaFontBase();

    BYTE unk_04[0x474];
};

class UMaterial;

// The engine's font: the library's, with a texture for each page of pictures.
class MagmaFont : public MagmaFontBase {
public:
    MagmaFont() : Textures(0) {}
    virtual ~MagmaFont();

    UMaterial **Textures;
};

class MagmaFontFactory {
public:
    virtual MagmaFontBase *CreateFont(void *Source);
};

// MagmaFontFactory::CreateFont
// Makes an empty font; one that is to be made from a source is refused.
MagmaFontBase *MagmaFontFactory::CreateFont(void *Source)
{
    if (Source)
        return 0;
    return new MagmaFont;
}

// Scaffolding for the link, not part of the unit.
MagmaFontBase *Driver_CreateFont(MagmaFontFactory *Factory)
{
    return Factory->CreateFont(0);
}
