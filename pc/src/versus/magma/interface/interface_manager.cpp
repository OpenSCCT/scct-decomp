// interface_manager.cpp -- the engine's menu system: its end, and the objects its menus show
#include "../../build.h"
#include "../../core/archive.h"
#include "font.h"
#include "image.h"
#include "system.h"
#include "interface_text.h"
#include "../../../unreal_types.h"
#include "../../core/file_manager.h"
#include "color.h"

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

// FMagmaImage::Serialize
inline void FMagmaImage::Serialize(FArchive &Ar)
{
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        if (Material)
            Ar << *(UObject **)&Material;
    }
}

void Escape(void *);
void SuperSerialize(FArchive &Ar);
TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh = 0);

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

// CreateMgmInterpolator
void CreateMgmInterpolator()
{
    GMgmInterpolator = new MgmInterpolator;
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

// FMagmaStream::Open
bool FMagmaStream::Open(const char *Path)
{
    Archive = GFileManager->CreateFileReader(appFromAnsi(Path), 0, GNull, 0);
    return Archive ? true : false;
}

// FMagmaStream::Read
void FMagmaStream::Read(void *Buffer, INT Bytes)
{
    if (Archive && Bytes)
        Archive->Serialize(Buffer, Bytes);
}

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

// Stands for the factory of materials.
MgmMaterial *CreateMaterial()
{
    return new FMagmaImage;
}

// Link scaffolding, not part of any unit.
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
