// unreal_objects.cpp -- the objects of the Magma library that load with the engine, and what makes
// them
//
// The names are invented.
#define MAGMA_WITH_EXCEPTIONS

#include "../../core/app_strings.h"
#include "../../core/archive.h"
#include "../../core/file_manager.h"
#include "../../materials/material.h"
#include "../../object/class.h"
#include "../../object/package.h"
#include "../lookups.h"
#include "file_managers.h"
#include "magma_manager.h"
#include "unreal_objects.h"

// GetFileManager: the manager that reads the files of a package
static inline FFileManager *GetFileManager()
{
    return GUsesSecondFileManager || GDeviceCanLoad ? GSecondFileManager : GFileManager;
}

// NewMagmaManager
CMagmaManager *NewMagmaManager()
{
    return new CMagmaManager;
}

namespace magma {

// StreamFactoryUnreal::CreateInputStream
InputStream *StreamFactoryUnreal::CreateInputStream()
{
    return new BinaryInputStream;
}

// MaterialUnreal::SetMaterial
void MaterialUnreal::SetMaterial(UMaterial *value)
{
    material = value;
    if (value) {
        region = Region(0, material->MaterialUSize(), 0, material->MaterialVSize());
        SetTextureSize(material->MaterialUSize(), material->MaterialVSize());
    } else {
        SetTextureSize(0, 0);
        region = Region(0, 0, 0, 0);
    }
}

// MaterialUnreal::ChangeDefaultMaterial
void MaterialUnreal::ChangeDefaultMaterial(Material *value, Material *previous)
{
    if (previous && this != previous && material == ((MaterialUnreal *)previous)->material)
        material = 0;
    if (!material && value)
        material = ((MaterialUnreal *)value)->material;
}

// MaterialUnreal::MaterialUnreal
MaterialUnreal::MaterialUnreal() : material(0), unk_18(false)
{
}

// MaterialUnreal::GetTexture
void *MaterialUnreal::GetTexture() const
{
    return material;
}

// MaterialUnreal::SetTexture
void MaterialUnreal::SetTexture(void *texture, int)
{
    SetMaterial((UMaterial *)texture);
}

// MaterialUnreal::Serialize: keeps the texture from the collector of unused objects
void MaterialUnreal::Serialize(FArchive &Ar)
{
    if (!Ar.IsLoading() && !Ar.IsSaving() && material)
        Ar << (UObject *&)material;
}

// ReaderFactoryUnreal::CreateMarkupReader
MarkupReader *ReaderFactoryUnreal::CreateMarkupReader(Package *package, const char *directory,
                                                             const PackageList &packages)
{
    return new MarkupReaderUnreal(package, directory, packages);
}

// ReaderFactoryUnreal::CreateBinaryReader
BinaryReader *ReaderFactoryUnreal::CreateBinaryReader(Package *package, const char *directory,
                                                             const PackageList &packages)
{
    return new BinaryReaderUnreal(package, directory, packages);
}

// FileUnreal::Open
bool FileUnreal::Open(const char *path)
{
    if (!GFileManager)
        return false;
    reader = GetFileManager()->CreateFileReader(appFromAnsi(path), 0, GNull);
    return reader ? true : false;
}

// FileUnreal::Read
void FileUnreal::Read(void *buffer, int size)
{
    if (reader && size)
        reader->Serialize(buffer, size);
}

// FileUnreal::GetSize
int FileUnreal::GetSize()
{
    if (!reader)
        return 0;
    return reader->TotalSize();
}

// ContentFactoryUnreal::CreateImage
Content *ContentFactoryUnreal::CreateImage()
{
    return new ImageUnreal;
}

// ContentFactoryUnreal::CreateMaterial
Material *ContentFactoryUnreal::CreateMaterial()
{
    return new MaterialUnreal;
}

// PushPageActionUnreal::Execute
void PushPageActionUnreal::Execute()
{
    Page *page = (Page *)link.area;
    if (page) {
        if (GetMagmaManager()->GetPageStack()->GetTopPage(false) != page)
            GetMagmaManager()->GetPageStack()->PushPage((Page *)link.GetArea(), IsTopLevel(), 0);
        SelectDefaultWidget((Page *)link.GetArea());
    }
}

// PopPageActionUnreal::Execute
void PopPageActionUnreal::Execute()
{
    if (GetMagmaManager()->GetPageStack())
        GetMagmaManager()->GetPageStack()->PopPage(false, 0);
}

// ActionFactoryUnreal::CreatePopPageAction
Action *ActionFactoryUnreal::CreatePopPageAction()
{
    return new PopPageActionUnreal;
}

// ActionFactoryUnreal::CreatePushPageAction
Action *ActionFactoryUnreal::CreatePushPageAction()
{
    return new PushPageActionUnreal;
}

// PackageUnreal::~PackageUnreal
PackageUnreal::~PackageUnreal()
{
    textures = 0;
}

// PackageUnreal::Serialize: keeps the textures from the collector of unused objects
void PackageUnreal::Serialize(FArchive &Ar)
{
    if (!Ar.IsLoading() && !Ar.IsSaving())
        Ar << (UObject *&)textures;
}

// PackageUnreal::Open
void PackageUnreal::Open()
{
    GetMagmaManager();
    textures = (UPackage *)UObject::CreatePackage(0, appFromAnsi(name.c_str()));
    textures->bDirty = 1;
}

// PackageUnreal::PackageUnreal
PackageUnreal::PackageUnreal(const char *inName) : Package(inName), textures(0)
{
}

// MarkupReaderUnreal::MarkupReaderUnreal
MarkupReaderUnreal::MarkupReaderUnreal(Package *package, const char *directory,
                                       const PackageList &packages)
    : MarkupReader(package, directory, packages)
{
}

// MarkupReaderUnreal::VisitPackage
void MarkupReaderUnreal::VisitPackage(Package &package)
{
    ((PackageUnreal &)package).Open();
    MarkupReader::VisitPackage(package);
}

// MarkupReaderUnreal::Load
bool MarkupReaderUnreal::Load(const char *fileName)
{
    char path[1024];
    strcpy(path, directory.c_str());
    if (*fileName != '\\')
        strcat(path, "\\");
    strcat(path, fileName);
    FArchive *reader = GetFileManager()->CreateFileReader(appFromAnsi(path), 0, GNull);
    if (!reader)
        return false;
    INT size = reader->TotalSize();
    char *text = (char *)GMalloc->Malloc(size + 1, L"Temporary");
    if (!text) {
        delete reader;
        return false;
    }
    reader->Serialize(text, size);
    if (reader->IsError()) {
        GMalloc->Free(text);
        delete reader;
        return false;
    }
    delete reader;
    text[size] = 0;
    bool parsed = document.SetDoc(text);
    GMalloc->Free(text);
    return parsed;
}

// BinaryReaderUnreal::BinaryReaderUnreal
BinaryReaderUnreal::BinaryReaderUnreal(Package *package, const char *directory,
                                       const PackageList &packages)
    : BinaryReader(package, directory, packages)
{
}

// BinaryReaderUnreal::VisitPackage
void BinaryReaderUnreal::VisitPackage(Package &package)
{
    ((PackageUnreal &)package).Open();
    BinaryReader::VisitPackage(package);
}

// BinaryReaderUnreal::EnableMaterialPool
void BinaryReaderUnreal::EnableMaterialPool(bool value)
{
    MaterialUnreal::pool.SetEnabled(value);
}

// BinaryReaderUnreal::EnableImagePool
void BinaryReaderUnreal::EnableImagePool(bool value)
{
    ImageUnreal::pool.SetEnabled(value);
}

// BinaryReaderUnreal::EnableRectShapePool
void BinaryReaderUnreal::EnableRectShapePool(bool value)
{
    RectShapeUnreal::pool.SetEnabled(value);
}

// BinaryReaderUnreal::EnablePushPageActionPool
void BinaryReaderUnreal::EnablePushPageActionPool(bool value)
{
    PushPageActionUnreal::pool.SetEnabled(value);
}

// BinaryReaderUnreal::EnablePopPageActionPool
void BinaryReaderUnreal::EnablePopPageActionPool(bool value)
{
    PopPageActionUnreal::pool.SetEnabled(value);
}

// BinaryReaderUnreal::ReserveMaterials
void BinaryReaderUnreal::ReserveMaterials(unsigned int count)
{
    MaterialUnreal::pool.Reserve(count, 0);
}

// BinaryReaderUnreal::ReserveImages
void BinaryReaderUnreal::ReserveImages(unsigned int count)
{
    ImageUnreal::pool.Reserve(count, 0);
}

// BinaryReaderUnreal::ReserveRectShapeKeyframes
void BinaryReaderUnreal::ReserveRectShapeKeyframes(unsigned int count)
{
    // BUG: takes the place of the function for the keyframes. The one for the shapes keeps the
    // library's pool.
    RectShapeUnreal::pool.Reserve(count, 0);
}

// BinaryReaderUnreal::ReservePushPageActions
void BinaryReaderUnreal::ReservePushPageActions(unsigned int count)
{
    PushPageActionUnreal::pool.Reserve(count, 0);
}

// BinaryReaderUnreal::ReservePopPageActions
void BinaryReaderUnreal::ReservePopPageActions(unsigned int count)
{
    PopPageActionUnreal::pool.Reserve(count, 0);
}

} // namespace magma
