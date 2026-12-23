// font_factory.cpp -- the factory that makes the Magma menu library's fonts
//
// Linked for the unwind section, whose delete takes the pointer in edx. magma/interface/objects.cpp
// holds the function's own unit.
#include "font.h"
#include "system.h"
#include "interface_text.h"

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
