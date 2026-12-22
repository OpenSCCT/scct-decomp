// versus_normalization_cubemap.h -- the cube map that turns a direction into a normal stored as a
// color. The base classes' virtual functions follow versus_base_texture.h. The names of the two
// classes are invented. The offsets come from the binary.

#ifndef VERSUS_NORMALIZATION_CUBEMAP_H
#define VERSUS_NORMALIZATION_CUBEMAP_H

#include "versus_base_texture.h"

#define SMALL_NUMBER (1.e-8f)

extern "C" __declspec(dllimport) double __cdecl floor(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline INT appFloor(FLOAT Value) { return (INT)floor(Value); }

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}

    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector operator/(FLOAT Scale) const
    {
        FLOAT InvScale = 1.f / Scale;
        return FVector(X * InvScale, Y * InvScale, Z * InvScale);
    }
    FVector operator+=(const FVector &V)
    {
        X += V.X;
        Y += V.Y;
        Z += V.Z;
        return *this;
    }
    inline FVector SafeNormal() const;
};

extern const FVector *GMath_Zero;

inline FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;

    if (SquareSum < SMALL_NUMBER) {
        return FVector(GMath_Zero->X, GMath_Zero->Y, GMath_Zero->Z);
    }
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

struct FColor {
    BYTE B, G, R, A;

    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA) : B(InB), G(InG), R(InR), A(InA) {}
};

BYTE CeilLogTwo(DWORD Value);

// One face: the direction of its first corner and the two edges that leave it.
class FNormalizationCubemapFace : public FTexture {
public:
    FVector Base;                       // 0x04
    FVector XVector;                    // 0x10
    FVector YVector;                    // 0x1c
    INT Size;                           // 0x28

    FNormalizationCubemapFace(FVector InBase, FVector InX, FVector InY, INT InSize)
        : Base(InBase), XVector(InX), YVector(InY), Size(InSize)
    {
    }

    virtual unsigned __int64 GetCacheId() { return 0; }
    virtual INT GetRevision() { return 1; }
    virtual FTexture *GetTextureInterface() { return this; }
    virtual INT GetWidth() { return Size; }
    virtual INT GetHeight() { return Size; }
    virtual INT GetFirstMip() { return 0; }
    virtual INT GetNumMips() { return 2; }
    virtual ETextureFormat GetFormat() { return TEXF_RGBA8; }
    virtual ETexClampMode GetUClamp() { return TC_Clamp; }
    virtual ETexClampMode GetVClamp() { return TC_Clamp; }
    virtual void *GetRawTextureData(INT MipIndex) { return 0; }
    virtual void GetTextureData(INT MipIndex, void *Dest, INT Pitch, ETextureFormat Format,
        UBOOL ColoredMips);
    virtual void UnloadRawTextureData(INT MipIndex) {}
    virtual UTexture *GetUTexture() { return 0; }
    virtual INT GetWidthBits() { return CeilLogTwo(Size); }
    virtual INT GetHeightBits() { return CeilLogTwo(Size); }
};

#pragma pack(push, 4)
class FNormalizationCubemap : public FCubemap {
public:
    FNormalizationCubemapFace Face0;    // 0x04
    FNormalizationCubemapFace Face1;    // 0x30
    FNormalizationCubemapFace Face2;    // 0x5c
    FNormalizationCubemapFace Face3;    // 0x88
    FNormalizationCubemapFace Face4;    // 0xb4
    FNormalizationCubemapFace Face5;    // 0xe0
    INT Size;                           // 0x10c
    unsigned __int64 CacheId;           // 0x110
    INT Revision;                       // 0x118

    FNormalizationCubemap(INT InSize);

    virtual unsigned __int64 GetCacheId() { return CacheId; }
    virtual INT GetRevision() { return Revision; }
    virtual FCubemap *GetCubemapInterface() { return this; }
    virtual INT GetWidth() { return Size; }
    virtual INT GetHeight() { return Size; }
    virtual INT GetFirstMip() { return 0; }
    virtual INT GetNumMips() { return 2; }
    virtual ETextureFormat GetFormat() { return TEXF_RGBA8; }
    virtual ETexClampMode GetUClamp() { return TC_Clamp; }
    virtual ETexClampMode GetVClamp() { return TC_Clamp; }
    virtual FTexture *GetFace(INT Face)
    {
        switch (Face) {
        case 0:
            return &Face0;
        case 1:
            return &Face1;
        case 2:
            return &Face2;
        case 3:
            return &Face3;
        case 4:
            return &Face4;
        case 5:
            return &Face5;
        default:
            return 0;
        }
    }
};
#pragma pack(pop)

#endif
