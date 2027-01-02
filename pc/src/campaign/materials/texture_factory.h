// texture_factory.h -- UTextureFactory, which makes textures from image files
//
// VIEW: UFactory, UTextureFactory, to be joined with object/object.h. The names of the members and of the functions
// below UObject are invented.
#ifndef CAMPAIGN_MATERIALS_TEXTURE_FACTORY_H
#define CAMPAIGN_MATERIALS_TEXTURE_FACTORY_H

#include "../object/class.h"
#include "../object/checked_cast.h"
#include "../object/object_flags.h"
#include "bitmap_helpers.h"

// Core.Factory: 0x68 bytes
class UFactory : public UObject {
public:
    // 24, 25: an object from a text or from bytes
    virtual UObject *CreateFromText(UClass *Class, UObject *InOuter, FName InName, DWORD InFlags, UObject *Context,
                                    const TCHAR *Type, const TCHAR *&Buffer, const TCHAR *BufferEnd,
                                    FOutputDevice *Ar);
    virtual UObject *CreateFromBytes(UClass *Class, UObject *InOuter, FName InName, DWORD InFlags, UObject *Context,
                                     const TCHAR *Type, const BYTE *&Buffer, const BYTE *BufferEnd,
                                     FOutputDevice *Ar);

    UClass        *SupportedClass;  // 0x28: what it makes
    BYTE           unk_2c[0x28];
    TArrayNoInit<FString> Formats;  // 0x54: an extension and a description, parted by a semicolon
    DWORD          bUnk60 : 1;      // 0x60
    INT            unk_64;
};

// Engine.TextureFactory: 0x68 bytes, table at 0x110beda4
class UTextureFactory : public UFactory {
public:
    void StaticConstructor();
    virtual UObject *CreateFromBytes(UClass *Class, UObject *InOuter, FName InName, DWORD InFlags, UObject *Context,
                                     const TCHAR *Type, const BYTE *&Buffer, const BYTE *BufferEnd,
                                     FOutputDevice *Ar);
    UBOOL FillUTexture(UTexture *Texture, INT Option2, const TCHAR *Filename, FOutputDevice *Ar);
};

#endif // CAMPAIGN_MATERIALS_TEXTURE_FACTORY_H
