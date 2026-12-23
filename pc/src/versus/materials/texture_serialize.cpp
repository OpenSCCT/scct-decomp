// texture_serialize.cpp -- a texture and its mipmaps in an archive
#include "texture_layout.h"

// Bits of GUglyHackFlags; the names describe what these two functions do with them.
enum {
    HACK_SkipObjectData = 0x08,     // the object part is left out and mipmaps load at once
    HACK_KeepDetailLoaded = 0x20    // only the mipmaps above the default detail stay lazy
};

// The mipmap array. A mipmap in a file stays there until it is used, unless a flag asks
// for its data now.
void SerializeMips(FArchive &Ar, UTexture *Texture, TArray<FMipmap> &Mips)
{
    Mips.CountBytes(Ar);
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << AR_INDEX(NewNum);
        Mips.Empty(NewNum);
        INT DefaultLOD = Texture->GetDefaultLOD();
        for (INT i = 0; i < NewNum; i++) {
            UBOOL SavedLazyLoad = GLazyLoad;
            if (!(GUglyHackFlags & HACK_KeepDetailLoaded) || i < DefaultLOD)
                GLazyLoad = 1;
            if (GUglyHackFlags & HACK_SkipObjectData)
                GLazyLoad = 0;
            Ar << *new(Mips) FMipmap;
            GLazyLoad = SavedLazyLoad;
        }
    } else {
        INT Num = Mips.Num();
        Ar << AR_INDEX(Num);
        for (INT i = 0; i < Mips.Num(); i++)
            Ar << Mips(i);
    }
}

// UTexture::Serialize: a parametric texture keeps no data in the file, only zeroed mipmaps.
void UTexture::Serialize(FArchive &Ar)
{
    if (!(GUglyHackFlags & HACK_SkipObjectData))
        UObject::Serialize(Ar);
    if ((Ar.IsSaving() || Ar.IsLoading()) && bParametric) {
        for (INT i = 0; i < Mips.Num(); i++)
            Mips(i).DataArray.Empty();
    }
    SerializeMips(Ar, this, Mips);
    if ((Ar.IsSaving() || Ar.IsLoading()) && bParametric) {
        for (INT i = 0; i < Mips.Num(); i++) {
            INT Size = Mips(i).USize * Mips(i).VSize;
            Mips(i).DataArray.FArray::Empty(sizeof(BYTE), Size);
            Mips(i).DataArray.AddZeroed(Size);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_UTexture_Serialize(UTexture *A, UTexture *B, FArchive *Ar)
{
    Escape(&GMalloc);
    Escape(&GLazyLoad);
    Escape(&GUglyHackFlags);
    A->UTexture::Serialize(*Ar);
    B->UTexture::Serialize(*Ar);
}
