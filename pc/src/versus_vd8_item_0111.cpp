// versus_vd8_item_0111.cpp -- the textures of the engine's Magma font: their end and their archive
#include "versus_core_archive.h"
#include "versus_magma_font.h"
#include "versus_malloc.h"

// FMagmaFont::~FMagmaFont
FMagmaFont::~FMagmaFont()
{
    GMalloc->Free(Textures);
}

// FMagmaFont::SerializeTextures
void FMagmaFont::SerializeTextures(FArchive &Ar)
{
    for (INT i = 0; i < PageCount; i++) {
        if (!Ar.IsLoading() && !Ar.IsSaving() && Textures[i])
            Ar << *(UObject **)&Textures[i];
    }
}

// Scaffolding for the link, not part of the unit.
extern void ExternalBarrier(FMagmaFont *Font, FArchive *Ar);
void Driver_1526f0(FMagmaFont *Font, FArchive *Ar)
{
    ExternalBarrier(Font, Ar);
    Font->SerializeTextures(*Ar);
    ExternalBarrier(Font, Ar);
    Font->SerializeTextures(*Ar);
}
