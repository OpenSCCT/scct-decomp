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

__declspec(noinline) FMipmap::FMipmap()
{
}

__declspec(noinline) FMipmap::FMipmap(BYTE InUBits, BYTE InVBits)
    : FMipmapBase(InUBits, InVBits), DataArray(USize * VSize)
{
}

__declspec(noinline) FMipmap::FMipmap(BYTE InUBits, BYTE InVBits, INT InSize)
    : FMipmapBase(InUBits, InVBits), DataArray(InSize)
{
}

template<class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}
template void TArray<FMipmap>::Empty(INT Slack);

// An index in one to five bytes, small values short.
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FCompactIndex &I)
{
    if (!Ar.IsLoading() && !Ar.IsSaving()) {
        Ar.Serialize(&I.Value, 4);
    } else {
        INT Original = I.Value;
        DWORD V = Original >= 0 ? Original : -Original;
        BYTE B0 = ((I.Value >= 0) ? 0 : 0x80) + ((V < 0x40) ? V : ((V & 0x3f) + 0x40));
        I.Value = 0;
        Ar << B0;
        if (B0 & 0x40) {
            V >>= 6;
            BYTE B1 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
            Ar << B1;
            if (B1 & 0x80) {
                V >>= 7;
                BYTE B2 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                Ar << B2;
                if (B2 & 0x80) {
                    V >>= 7;
                    BYTE B3 = (V < 0x80) ? V : ((V & 0x7f) + 0x80);
                    Ar << B3;
                    if (B3 & 0x80) {
                        V >>= 7;
                        BYTE B4 = V;
                        Ar << B4;
                        I.Value = B4;
                    }
                    I.Value = (I.Value << 7) + (B3 & 0x7f);
                }
                I.Value = (I.Value << 7) + (B2 & 0x7f);
            }
            I.Value = (I.Value << 7) + (B1 & 0x7f);
        }
        I.Value = (I.Value << 6) + (B0 & 0x3f);
        if (B0 & 0x80)
            I.Value = -I.Value;
    }
    return Ar;
}

// TArray<BYTE> in one block.
__declspec(noinline) FArchive &operator<<(FArchive &Ar, TArray<BYTE> &A)
{
    Ar.CountBytes(A.ArrayNum, A.ArrayMax);
    Ar << AR_INDEX(A.ArrayNum);
    if (Ar.IsLoading()) {
        A.ArrayMax = A.ArrayNum;
        if (!A.Data) {
            if (!A.ArrayNum)
                return Ar;
            A.Data = GMalloc->Malloc(A.ArrayNum, L"TArray<BYTE>");
        } else if (A.ArrayNum) {
            A.FArray::Realloc(sizeof(BYTE));
        } else {
            A.Empty();
            return Ar;
        }
    }
    Ar.Serialize(A.Data, A.ArrayNum);
    return Ar;
}

// TLazyArray<BYTE>, whose data may stay in the file until it is needed.
__declspec(noinline) FArchive &operator<<(FArchive &Ar, TLazyArray<BYTE> &This)
{
    if (Ar.IsLoading()) {
        INT SeekPos = 0;
        if (Ar.Ver() <= 61) {
            Ar.AttachLazyLoader(&This);
            INT SkipCount;
            Ar << AR_INDEX(SkipCount);
            // The position is read and not used.
            Ar.Tell();
            return Ar;
        }
        if (Ar.Ver() >= 0xaf) {
            INT Skip;
            Ar << Skip << (TArray<BYTE> &)This;
            return Ar;
        }
        Ar << SeekPos;
        if (GUglyHackFlags & 8)
            Ar << (TArray<BYTE> &)This;
        else
            Ar.AttachLazyLoader(&This);
        if (!GLazyLoad)
            This.Load();
        Ar.Seek(SeekPos);
    } else if (Ar.IsSaving() && Ar.Ver() > 61) {
        if (Ar.Ver() >= 0xaf) {
            INT Skip = 0;
            Ar << Skip << (TArray<BYTE> &)This;
        } else {
            // The end position is written over the first word later.
            INT CountPos = Ar.Tell();
            Ar << CountPos << (TArray<BYTE> &)This;
            INT EndPos = Ar.Tell();
            Ar.Seek(CountPos);
            Ar << EndPos;
            Ar.Seek(EndPos);
        }
    } else {
        Ar << (TArray<BYTE> &)This;
    }
    return Ar;
}

// The detail level that the client's options give this texture's set.
struct FViewportSizeInfo { BYTE unk_00[0x34]; INT Size; };
struct FTextureDetailOptions {
    BYTE unk_00[0x7c];
    INT DetailBias[9];
    FViewportSizeInfo *Device;
};
extern FTextureDetailOptions *GTextureDetailOptions;    // 0x10c9245c
template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}
__declspec(noinline) INT UTexture::GetDefaultLOD()
{
    INT LOD;
    if (GTextureDetailOptions == 0)
        LOD = NormalLOD;
    else
        LOD = GTextureDetailOptions->DetailBias[LODSet] - GTextureDetailOptions->Device->Size / 2 + NormalLOD;
    return Clamp(LOD, MinLOD, MaxLOD);
}
