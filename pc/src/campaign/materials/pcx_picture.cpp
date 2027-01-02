// pcx_picture.cpp -- the unpacking of a PCX file into a texture
#include "bitmap_helpers.h"

// FPCXHelper::FillTexture: unpacks the run lengths of a PCX file into the first mip. The name is invented.
void FPCXHelper::FillTexture(UTexture *Texture, INT Option2)
{
    if (!bKeepsFormat) {
        Texture->Format = Format;
        Texture->Init(Width, Height);
        Texture->PostLoad();
    }
    if (File->NumPlanes == 1 && File->BitsPerPixel == 8) {
        BYTE *Dest = &Texture->Mips(0).DataArray(0);
        BYTE *End = Dest + Texture->Mips(0).DataArray.Num();
        const BYTE *Source = Buffer + sizeof(FPCXFile);
        while (Dest < End) {
            BYTE Color = *Source++;
            if ((Color & 0xc0) == 0xc0) {
                INT Count = Color & 0x3f;
                Color = *Source++;
                appMemset(Dest, Color, Min<INT>(Count, End - Dest));
                Dest += Count;
            } else {
                *Dest++ = Color;
            }
        }
    } else if (File->NumPlanes == 3 && File->BitsPerPixel == 8) {
        const BYTE *Source = Buffer + sizeof(FPCXFile);
        INT LineSize = Min<INT>(File->BytesPerLine, Width);
        TArray<BYTE> *Data = &Texture->Mips(0).DataArray;
        for (INT Y = 0; Y < Height; Y++) {
            INT RunLength = 0;
            BYTE Color = 0;
            for (INT Plane = 2; Plane >= 0; Plane--) {
                INT Count;
                for (INT X = 0; X < LineSize; X += Count) {
                    if (!RunLength) {
                        Color = *Source++;
                        if ((Color & 0xc0) == 0xc0) {
                            Count = Min(Color & 0x3f, LineSize - X);
                            RunLength = (Color & 0x3f) - Count;
                            Color = *Source++;
                        } else {
                            Count = 1;
                        }
                    } else {
                        Count = Min(RunLength, LineSize - X);
                        RunLength -= Count;
                    }
                    for (INT i = X; i < X + Count; i++)
                        (*Data)((Y * Width + i) * 4 + Plane) = Color;
                }
            }
        }
    }
}
