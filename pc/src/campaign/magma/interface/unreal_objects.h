// unreal_objects.h -- the objects of the Magma library that draw and load with the engine
//
// The program exports magma::PixmapFontUnreal::Load. The other classes follow that pattern, and
// their names and all others are invented.
#ifndef CAMPAIGN_MAGMA_INTERFACE_UNREAL_OBJECTS_H
#define CAMPAIGN_MAGMA_INTERFACE_UNREAL_OBJECTS_H

#include "../actions.h"
#include "../binary_reader.h"
#include "../contents.h"
#include "../factories.h"
#include "../manager.h"
#include "../markup_reader.h"
#include "../materials.h"
#include "../package.h"
#include "../streams.h"

class FArchive;
class UMaterial;
class UPackage;

namespace magma {

// Vtable at VA 0x110de330.
class ImageUnreal : public Image {
public:
    DECLARE_MAGMA_POOL(ImageUnreal)

    ImageUnreal() {}
    virtual void Draw();
    virtual int GetType() const { return CONTENT_Image; }
};

// The program never makes one. The reader still reserves memory for it.
class RectShapeUnreal : public RectShape {
public:
    DECLARE_MAGMA_POOL(RectShapeUnreal)
};

// Vtable at VA 0x110db414.
class MaterialUnreal : public Material {
public:
    DECLARE_MAGMA_POOL(MaterialUnreal)

    MaterialUnreal();
    virtual void Load(Package *package, const char *directory, const char *fileName);
    virtual void ChangeDefaultMaterial(Material *material, Material *previous);
    virtual void *GetTexture() const;
    virtual void SetTexture(void *texture, int);

    void SetMaterial(UMaterial *value);             // 0x1dd1b0
    void Serialize(FArchive &Ar);                   // 0x1dd350

    UMaterial *material;
    bool unk_18;
};

// Vtable at VA 0x110de37c.
class PopPageActionUnreal : public PopPageAction {
public:
    DECLARE_MAGMA_POOL(PopPageActionUnreal)

    PopPageActionUnreal() {}
    virtual void Execute();
};

// Vtable at VA 0x110de394.
class PushPageActionUnreal : public PushPageAction {
public:
    DECLARE_MAGMA_POOL(PushPageActionUnreal)

    PushPageActionUnreal() {}
    virtual void Execute();
};

// Keeps the textures of a package together. Vtable at VA 0x110de4b0.
class PackageUnreal : public Package {
public:
    PackageUnreal(const char *inName);
    virtual ~PackageUnreal();

    void Open();                                    // 0x214ea0
    void Serialize(FArchive &Ar);                   // 0x214e70

    UPackage *textures;
};

// Reads through the file manager. Vtable at VA 0x110de318.
class FileUnreal : public FileAccess {
public:
    DECLARE_MAGMA_ALLOCATION

    FileUnreal() : reader(0) {}
    virtual ~FileUnreal() { Close(); }
    virtual bool Open(const char *path);
    virtual void Close()
    {
        delete reader;
        reader = 0;
    }
    virtual void Read(void *buffer, int size);
    virtual int GetSize();

    FArchive *reader;
};

// Vtable at VA 0x110de808.
class MarkupReaderUnreal : public MarkupReader {
public:
    DECLARE_MAGMA_ALLOCATION

    MarkupReaderUnreal(Package *package, const char *directory, const PackageList &packages);
    virtual void VisitPackage(Package &package);
    virtual bool Load(const char *fileName);
};

// Vtable at VA 0x110de8c8.
class BinaryReaderUnreal : public BinaryReader {
public:
    DECLARE_MAGMA_ALLOCATION

    BinaryReaderUnreal(Package *package, const char *directory, const PackageList &packages);
    virtual void VisitPackage(Package &package);

    virtual void ReserveMaterials(unsigned int count);
    virtual void ReserveImages(unsigned int count);
    virtual void ReserveRectShapeKeyframes(unsigned int count);
    virtual void ReservePushPageActions(unsigned int count);
    virtual void ReservePopPageActions(unsigned int count);
    virtual void EnableMaterialPool(bool value);
    virtual void EnableImagePool(bool value);
    virtual void EnableRectShapePool(bool value);
    virtual void EnablePushPageActionPool(bool value);
    virtual void EnablePopPageActionPool(bool value);
};

// Vtable at VA 0x110db3b4.
class ContentFactoryUnreal : public ContentFactory {
public:
    virtual Content *CreateImage();
    virtual Content *CreateText();
    virtual Content *CreateRectShape();
    virtual Content *CreatePlaceholder();
    virtual Material *CreateMaterial();
};

// Vtable at VA 0x110db3c8.
class ActionFactoryUnreal : public ActionFactory {
public:
    virtual Action *CreatePushPageAction();
    virtual Action *CreatePopPageAction();
};

// Vtable at VA 0x110db358.
class ReaderFactoryUnreal : public ReaderFactory {
public:
    virtual MarkupReader *CreateMarkupReader(Package *package, const char *directory,
                                                    const PackageList &packages);
    virtual BinaryReader *CreateBinaryReader(Package *package, const char *directory,
                                                    const PackageList &packages);
};

// Vtable at VA 0x110db370.
class StreamFactoryUnreal : public StreamFactory {
public:
    virtual InputStream *CreateInputStream();
};

// Vtable at VA 0x110db378.
class HostUnreal : public Host {
public:
    virtual FileAccess *CreateFileAccess();
    virtual void *HostSlot2();
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_INTERFACE_UNREAL_OBJECTS_H
