// texture_factory.cpp -- what UTextureFactory reads, and textures filled from files
#include "../core/app_text.h"
#include "../core/files.h"
#include "../magma/interface/file_managers.h"
#include "texture_factory.h"
#include "texture_bytes.h"

// The manager that reads the files at hand. The name is invented.
inline FFileManager *GetFileManager()
{
    return GUsesSecondFileManager || GDeviceCanLoad ? GSecondFileManager : GFileManager;
}

// UTextureFactory::StaticConstructor: sets what the factory makes and which files it takes. The engine calls a function
// of this name for every class.
void UTextureFactory::StaticConstructor()
{
    SupportedClass = UTexture::StaticClass();
    new(Formats) FString(L"bmp;Bitmap files;pcx;PC Painbrush files");
    bUnk60 = 0;
}

// UTextureFactory::FillUTexture: reads an image file into a texture that is there already. The name is the one of its
// own message.
UBOOL UTextureFactory::FillUTexture(UTexture *Texture, INT Option2, const TCHAR *Filename, FOutputDevice *Ar)
{
    UBOOL Result = 1;
    TArray<BYTE> Data;
    if (!appLoadFileToArray(Data, Filename, GetFileManager())) {
        Ar->Logf(LocalizeError(L"NoFindImport", L"Core", 0), Filename);
        return 0;
    }
    Data.AddItem(0);
    FTextureFile *Helper = MakeBitmapHelper(&Data(0), Data.Num() - 1, *Ar);
    if (!Helper) {
        Ar->Logf(L"Bad image format for texture import");
        return 0;
    }
    if (Helper->HasPalette())
        Ar->Logf(L"UTextureFactory::FillUTexture dont support palette for DDS");
    Helper->FillTexture(Texture, Option2);
    if (Texture->Format == TEXF_NODATA) {
        Ar->Log(L"DDS format not supported");
        Result = 0;
    }
    delete Helper;
    return Result;
}

// The function of texture_bytes.h, which the compiler also kept as one of its own.
extern INT (*const GTextureBytes)(INT, INT) = &GetTextureBytes;
