// versus_magma_font_factory.cpp -- the factory that makes the Magma menu library's fonts
//
// Linked for the unwind section, whose delete takes the pointer in edx. versus_magma_objects.cpp
// holds the function's own unit.
#include "versus_magma_font.h"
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

// Scaffolding for the link, not part of the unit.
MgmFontBase *Driver_CreateFont(FMagmaFontFactory *Factory)
{
    return Factory->Create(0);
}
