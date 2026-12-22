// versus_texture_dxt3_decode.cpp -- expands a DXT3 texture into 32-bit pixels
#include "versus_build.h"
typedef unsigned long DWORD;
typedef int INT;
typedef unsigned short TCHAR;
template<class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template<class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

class FMalloc { public: virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0; };
extern FMalloc *GMalloc;
// Expands DXT3 color and 4-bit alpha blocks into 32-bit ARGB pixels.
void DecompressDXT3(const DWORD *Src, INT Width, INT Height, DWORD *Dest)
{
    INT BlockW = Min(4, Width);
    INT BlockH = Min(4, Height);
    DWORD *End = Dest + Width * Height;
    const DWORD *In = Src;
    DWORD *Block = Dest;
    for (INT by = 0; by < Max(Height / 4, 1); by++)
    {
        for (INT bx = 0; bx < Max(Width / 4, 1); bx++)
        {
            DWORD AlphaLo = In[0];
            DWORD AlphaHi = In[1];
            DWORD Colors  = In[2];
            DWORD Indices = In[3];
            In += 4;

            DWORD Color[4];
            // Expand the two RGB565 end points to 8 bits per channel, in place.
            DWORD R0 = (((Colors & 0xf800) << 5) | (Colors & 0xe000)) << 3;
            DWORD G0 = ((Colors & 0x07e0) << 5) | ((Colors >> 1) & 0x300);
            DWORD B0 = ((Colors & 0x001f) << 3) | ((Colors >> 2) & 0x7);
            DWORD R1 = ((Colors & 0xf8000000) | ((Colors >> 5) & 0x7000000)) >> 8;
            DWORD G1 = (((Colors >> 6) & 0x180000) | (Colors & 0x7e00000)) >> 11;
            DWORD B1 = (((Colors >> 5) & 0xe000) | (Colors & 0x1f0000)) >> 13;
            Color[0] = B0 | G0 | R0;
            Color[1] = B1 | G1 | R1;
            Color[2] = (((G1 * 11 + G0 * 21) & 0x1fe000) | ((B1 * 11 + B0 * 21) & 0x1fe0) | ((R1 * 11 + R0 * 21) & 0x1fe00000)) >> 5;
            Color[3] = (((G1 * 21 + G0 * 11) & 0x1fe000) | ((B1 * 21 + B0 * 11) & 0x1fe0) | ((R1 * 21 + R0 * 11) & 0x1fe00000)) >> 5;

            DWORD *Row = Block;
            for (INT y = 0; y < BlockH; y++)
            {
                for (INT x = 0; x < BlockW; x++)
                {
                    DWORD *Pixel = &Row[x];
                    if (Pixel >= End)
                        return;
                    if (y < 2) {
                        *Pixel = (((AlphaLo & 15) | (AlphaLo << 4)) << 24) | Color[Indices & 3];
                        AlphaLo >>= 4;
                        Indices >>= 2;
                    } else {
                        *Pixel = (((AlphaHi & 15) | (AlphaHi << 4)) << 24) | Color[Indices & 3];
                        AlphaHi >>= 4;
                        Indices >>= 2;
                    }
                }
                Row += Width;
            }
            Block += BlockW;
        }
        Block += Width * 3;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_f3560(const DWORD *Src, INT Width, INT Height, DWORD **Dest)
{
    DWORD *Pixels = (DWORD *)GMalloc->Malloc(Width * Height * 4, L"new");
    *Dest = Pixels;
    DecompressDXT3(Src, Width, Height, Pixels);
}
