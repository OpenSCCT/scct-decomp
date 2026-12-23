// versus_vd8_item_0091.cpp -- the engine's menu system: its end, and the objects its menus show
#include "versus_core_archive.h"
#include "versus_magma_font.h"
#include "versus_magma_image.h"
#include "versus_magma_system.h"
#include "versus_magma_text.h"

// FMagmaManager::~FMagmaManager
FMagmaManager::~FMagmaManager()
{
    delete GMgmInterpolator;
    GMgmInterpolator = 0;
    MagmaShutdownA();
    MagmaShutdownB();
    MagmaShutdownC();
    MagmaShutdownD();
}

// CreateMgmInterpolator
void CreateMgmInterpolator()
{
    GMgmInterpolator = new MgmInterpolator;
}

// FMagmaImage::Serialize
inline void FMagmaImage::Serialize(FArchive &Ar)
{
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        if (Material)
            Ar << *(UObject **)&Material;
    }
}

// FMagmaFont::SerializeTextures
void FMagmaFont::SerializeTextures(FArchive &Ar)
{
    for (INT i = 0; i < PageCount; i++) {
        if (!Ar.IsLoading() && !Ar.IsSaving()) {
            if (Textures[i])
                Ar << *(UObject **)&Textures[i];
        }
    }
}

// FMagmaManager::Serialize
void FMagmaManager::Serialize(FArchive &Ar)
{
    if (Ar.IsLoading() || Ar.IsSaving())
        return;

    for (MgmPackageList::iterator It = Packages.begin(); It != Packages.end(); ++It) {
        for (MgmMaterialVector::iterator Image = (*It)->Materials.begin();; ++Image) {
            MgmMaterialVector::iterator End = (*It)->Materials.end();
            if (Image == End)
                break;
            static_cast<FMagmaImage *>(*Image)->Serialize(Ar);
        }
    }

    for (INT i = 0; i < GetMgmFontCache()->GetCount(); i++)
        static_cast<FMagmaFont *>(GetMgmFontCache()->GetFont(i).operator->())->SerializeTextures(Ar);
}

// Scaffolding for LTCG links, not part of the units.
void Escape(void *);
void SuperSerialize(FArchive &Ar);

void Driver_14c280()
{
    Escape(&GMalloc);
    Escape(new FMagmaHost);
}

void Driver_14c350(FArchive &Ar)
{
    Escape(&GMalloc);
    Escape(&GMgmMenuSystem);
    SuperSerialize(Ar);
    GMgmMenuSystem->Serialize(Ar);
}
