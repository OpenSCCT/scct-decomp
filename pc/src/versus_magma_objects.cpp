// versus_magma_objects.cpp -- small objects the engine hands to the Magma menu library
//
// Class names are invented; the vtables that hold these functions name the classes.
#include "versus_build.h"
#include "versus_malloc.h"

extern const TCHAR GMagmaAllocTag[];

inline void *__cdecl operator new(unsigned int Size) { return GMalloc->Malloc(Size, GMagmaAllocTag); }
inline void __cdecl operator delete(void *Ptr) { GMalloc->Free(Ptr); }

// The library's font; its constructor is the unit at 0x2a3140.
class MagmaFontBase {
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

    UMaterial **Textures;       // 0x478
};

// The factory whose vtable is FMagmaHandlerE_14c100's.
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

// The library's image; its destructor is the unit at 0x150c40.
class MagmaImageBase {
public:
    virtual ~MagmaImageBase();
};

// The engine's image, vtable FMagmaStream_1541a0.
class MagmaImage : public MagmaImageBase {
public:
    MagmaImage();
};

// MagmaImage::MagmaImage stands for the factory that makes one; it makes the compiler write the
// class's vtable and with it the deleting destructor.
MagmaImage::MagmaImage()
{
}

// Four colour channels as numbers from zero to one.
class FMagmaColor {
public:
    FMagmaColor();

    FLOAT B, G, R, A;
};

// FMagmaColor::FMagmaColor
// Starts as opaque white.
FMagmaColor::FMagmaColor() : B(1.0f), G(1.0f), R(1.0f), A(1.0f)
{
}
