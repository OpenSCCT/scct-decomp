// versus_magma_objects.cpp -- small objects the engine hands to the Magma menu library
#include "versus_magma_color.h"
#include "versus_magma_font.h"
#include "versus_magma_image.h"
#include "versus_magma_system.h"
#include "versus_magma_text.h"

// FMagmaFontFactory::Create
// Makes an empty font. The engine has only the one kind.
MgmFontBase *FMagmaFontFactory::Create(INT Kind)
{
    if (Kind)
        return 0;
    return new FMagmaFont;
}

// FMagmaColor::FMagmaColor
// Starts as opaque white.
FMagmaColor::FMagmaColor() : B(1.0f), G(1.0f), R(1.0f), A(1.0f)
{
}

// Stands for the factory of materials: the constructor call makes the compiler write the vtable
// and with it the destructors, MgmMaterial's among them.
MgmMaterial *CreateMaterial()
{
    return new FMagmaImage;
}
