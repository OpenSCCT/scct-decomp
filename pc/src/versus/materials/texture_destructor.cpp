// texture_destructor.cpp -- the texture's destructor
//
// UTexture is the class whose vtable is at 0x10c03f10; materials/texture_layout.h lists its
// members.
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

class FArray {
public:
    ~FArray();

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    ~TArray();
};

struct FMipmap;

class UBitmapMaterial : public UObject {
public:
    virtual ~UBitmapMaterial();
    BYTE unk_28[0x64 - 0x28];
};

class UTexture : public UBitmapMaterial {
public:
    virtual ~UTexture();

    BYTE            unk_64[0x70 - 0x64];
    TArray<FMipmap> Mips;
};

// UTexture::~UTexture
UTexture::~UTexture()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_TextureDestructor(UTexture *Texture)
{
    Texture[0].UTexture::~UTexture();
    Texture[1].UTexture::~UTexture();
}
