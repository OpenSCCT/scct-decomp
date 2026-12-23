// image.h -- the engine's images for the Magma library
//
// Class and member names are invented; they follow their roles.
#ifndef VERSUS_MAGMA_INTERFACE_IMAGE_H
#define VERSUS_MAGMA_INTERFACE_IMAGE_H

#include "../contents.h"
#include "../files.h"

class FArchive;
class UMaterial;

// The rectangle of an engine material. 0x30 bytes; vtable at VA 0x10c032dc.
class FMagmaImage : public MgmMaterial {
public:
    FMagmaImage() : Material(0) {}
    virtual void Load(MgmPackage *Package, const char *Directory, const char *FileName);
    virtual void ChangeDefaultMaterial(MgmMaterial *NewDefault, MgmMaterial *OldDefault);
    virtual MgmPoint GetSize();

    void SetMaterial(UMaterial *InMaterial);
    void Serialize(FArchive &Ar);

    UMaterial *Material;                        // 0x2c
};

// An image on a page. 0x10 bytes; vtable at VA 0x10c03218.
class FMagmaImageItem : public MgmImage {
public:
    virtual ~FMagmaImageItem() {}
    virtual void Draw();

    FMagmaImage *GetImage() const { return static_cast<FMagmaImage *>(Material); }
};

#endif
