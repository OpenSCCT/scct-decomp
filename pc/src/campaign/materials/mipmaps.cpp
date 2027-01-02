// mipmaps.cpp -- one size of a texture and the array of bytes that holds its texels
#include "texture_object.h"

// The bytes of an array lie in the file as they lie in memory.
template<> struct TPlainElement<BYTE> { enum { Value = 1 }; };

// TArray<BYTE>::TArray: copies all bytes at once. Other element types are copied one by one.
template<> TArray<BYTE>::TArray(const TArray<BYTE> &Other) : TArrayStorage<BYTE>(Other.ArrayNum, sizeof(BYTE))
{
    appMemcpy(Data, Other.Data, ArrayNum);
}

// FMipmapBase::FMipmapBase: a size that is given by the powers of two, without texels
FMipmapBase::FMipmapBase(BYTE InUBits, BYTE InVBits)
    : DataPtr(0), USize(1 << InUBits), VSize(1 << InVBits), UBits(InUBits), VBits(InVBits)
{
}

// The functions of templates and of classes that retail keeps as functions of their own.
typedef TArray<BYTE> FByteArray;
typedef TLazyArray<BYTE> FLazyByteArray;
typedef TArray<FMipmap> FMipmapArray;
FArchive &operator<<(FArchive &Ar, TLazyArray<BYTE> &Array);

extern FByteArray &(FByteArray::*const GAssignBytes)(const FByteArray &) = &FByteArray::operator=;
extern FLazyByteArray &(FLazyByteArray::*const GAssignLazyBytes)(const FLazyByteArray &) = &FLazyByteArray::operator=;
extern FMipmap &(FMipmap::*const GAssignMipmap)(const FMipmap &) = &FMipmap::operator=;
extern void (FMipmap::*const GClearMipmap)() = &FMipmap::Clear;
extern void (FMipmapArray::*const GResetMipmaps)() = &FMipmapArray::Reset;
extern FArchive &(*const GStoreBytes)(FArchive &, FByteArray &) = &operator<<;
extern FArchive &(*const GStoreLazyBytes)(FArchive &, FLazyByteArray &) = &operator<<;
extern void *(*const GNewByte)(unsigned int, FByteArray &) = &operator new;
template void TArray<BYTE>::Empty(INT);

// A copy of a size of a texture; it is here to have the compiler make the function.
void CopyMipmap(FMipmap *Place, const FMipmap &Other)
{
    new (Place) FMipmap(Other);
}
