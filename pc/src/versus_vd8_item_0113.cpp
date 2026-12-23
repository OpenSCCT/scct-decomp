// w4_item_0113.cpp -- Versus Magma interface factories, localization, and color helpers
// (RVA 0x154140-0x154472)

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_magma_color.h"
#include "versus_magma_image.h"
#include "versus_magma_system.h"
#include "versus_magma_text.h"
#include <wchar.h>

extern const TCHAR *__cdecl Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package);

// FMagmaContentFactory::CreateImage
MgmContent *FMagmaContentFactory::CreateImage()
{
    return new FMagmaImageItem;
}

// FMagmaContentFactory::CreateMaterial
MgmMaterial *FMagmaContentFactory::CreateMaterial()
{
    return new FMagmaImage;
}

// FMagmaContentFactory::LocalizeText
const TCHAR *FMagmaContentFactory::LocalizeText(const TCHAR *Section, const TCHAR *Key)
{
    if (wcsstr(Key, L"CMN_") == Key)
        return Localize(L"CommonTags", Key, L"Magma");
    return Localize(Section, Key, L"Magma");
}

// FMagmaColor::FMagmaColor
FMagmaColor::FMagmaColor(DWORD Color)
{
    const FLOAT Scale = 1.0f / 255.0f;
    B = (FLOAT)(Color & 0xff) * Scale;
    G = (FLOAT)((Color >> 8) & 0xff) * Scale;
    R = (FLOAT)((Color >> 16) & 0xff) * Scale;
    A = (FLOAT)(Color >> 24) * Scale;
}

// FMagmaColor::operator DWORD
FMagmaColor::operator DWORD() const
{
    DWORD dwA = A >= 1.0f ? 0xff : A <= 0.0f ? 0x00 : (DWORD)(A * 255.0f + 0.5f);
    DWORD dwR = R >= 1.0f ? 0xff : R <= 0.0f ? 0x00 : (DWORD)(R * 255.0f + 0.5f);
    DWORD dwG = G >= 1.0f ? 0xff : G <= 0.0f ? 0x00 : (DWORD)(G * 255.0f + 0.5f);
    DWORD dwB = B >= 1.0f ? 0xff : B <= 0.0f ? 0x00 : (DWORD)(B * 255.0f + 0.5f);
    return (((dwA << 8) | dwR) << 8 | dwG) << 8 | dwB;
}

// FMagmaColor::operator*
FMagmaColor FMagmaColor::operator*(const FMagmaColor &Other) const
{
    return FMagmaColor(B * Other.B, G * Other.G, R * Other.R, A * Other.A);
}

// Scaffolding for the LTCG link, not part of the unit.
void Escape(void *);
void Driver_154450(FMagmaColor *Out, const FMagmaColor *A, const FMagmaColor *B, INT Mode)
{
    if (Mode == 0) {
        *Out = A[0] * B[0];
        Escape(Out);
    } else if (Mode == 1) {
        *Out = A[1] * B[1];
        Escape(Out);
    } else if (Mode == 2) {
        *Out = A[2] * B[2];
        Escape(Out);
    } else if (Mode == 3) {
        *Out = A[3] * B[3];
        Escape(Out);
    } else if (Mode == 4) {
        *Out = A[4] * B[4];
        Escape(Out);
    } else if (Mode == 5) {
        *Out = A[5] * B[5];
        Escape(Out);
    } else if (Mode == 6) {
        *Out = A[6] * B[6];
        Escape(Out);
    } else if (Mode == 7) {
        *Out = A[7] * B[7];
        Escape(Out);
    } else if (Mode == 8) {
        *Out = A[8] * B[8];
        Escape(Out);
    } else if (Mode == 9) {
        *Out = A[9] * B[9];
        Escape(Out);
    } else if (Mode == 10) {
        *Out = A[10] * B[10];
        Escape(Out);
    } else if (Mode == 11) {
        *Out = A[11] * B[11];
        Escape(Out);
    }
}
