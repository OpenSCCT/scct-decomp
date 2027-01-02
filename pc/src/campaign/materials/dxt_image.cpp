// dxt_image.cpp -- FDXTImage: turns a texture in one of the block formats DXT1, DXT3 and DXT5 into plain pixels.

#include "../core/app_text.h"
#include "../core/engine_allocator.h"
#include "../core/feedback_context.h"
#include "../core/file_manager.h"
#include "../core/memory_allocator.h"

// A colour of 16 bits
struct FColor565 {
    DWORD B : 5;
    DWORD G : 6;
    DWORD R : 5;
};

// A colour of the plain picture
struct FColor8888 {
    BYTE R, G, B, A;
};

// 4 by 4 pixels: two colours, and two bits for each pixel that choose between them and two in the middle
struct FDXTColorBlock {
    _WORD Color0;
    _WORD Color1;
    BYTE  Rows[4];
};

// The opacity of 4 by 4 pixels, four bits each
struct FDXTAlphaBlock {
    _WORD Rows[4];
};

// The opacity of 4 by 4 pixels: two values, and three bits for each pixel that choose between them and six in the middle
struct FDXTBlendedAlphaBlock {
    BYTE Alpha0;
    BYTE Alpha1;
    BYTE Bits[6];
};

// A texture that is being decompressed: 0x18 bytes. The class and its names are invented.
class FDXTImage {
public:
    FDXTImage() : Blocks(0), Pixels(0) {}
    virtual ~FDXTImage() { GMalloc->Free(Pixels); }

    void SaveRaw();                 // 0x1aba70
    void DecompressDXT1();          // 0x1abb70
    void DecompressDXT3();          // 0x1abc50
    void DecompressDXT5();          // 0x1abd80

    BYTE *Blocks;       // 0x4
    BYTE *Pixels;       // 0x8
    INT   Format;       // 0xc
    INT   Width;        // 0x10
    INT   Height;       // 0x14
};

// Gets the four colours of a block. The name is invented.
void GetBlockColors(FDXTColorBlock *Block, FColor8888 *Color0, FColor8888 *Color1, FColor8888 *Color2, FColor8888 *Color3,
                    _WORD *Temp)
{
    FColor565 *Color = (FColor565 *)&Block->Color0;
    Color0->A = 0xff;
    Color0->R = (BYTE)Color->R;
    Color0->R <<= 3;
    Color0->G = (BYTE)Color->G;
    Color0->G <<= 2;
    Color0->B = (BYTE)Color->B;
    Color0->B <<= 3;
    Color = (FColor565 *)&Block->Color1;
    Color1->A = 0xff;
    Color1->R = (BYTE)Color->R;
    Color1->R <<= 3;
    Color1->G = (BYTE)Color->G;
    Color1->G <<= 2;
    Color1->B = (BYTE)Color->B;
    Color1->B <<= 3;
    if (Block->Color0 > Block->Color1) {
        *Temp = (_WORD)((Color0->R * 2 + Color1->R) / 3);
        Color2->R = (BYTE)*Temp;
        *Temp = (_WORD)((Color0->G * 2 + Color1->G) / 3);
        Color2->G = (BYTE)*Temp;
        *Temp = (_WORD)((Color0->B * 2 + Color1->B) / 3);
        Color2->B = (BYTE)*Temp;
        Color2->A = 0xff;
        *Temp = (_WORD)((Color0->R + Color1->R * 2) / 3);
        Color3->R = (BYTE)*Temp;
        *Temp = (_WORD)((Color0->G + Color1->G * 2) / 3);
        Color3->G = (BYTE)*Temp;
        *Temp = (_WORD)((Color0->B + Color1->B * 2) / 3);
        Color3->B = (BYTE)*Temp;
        Color3->A = 0xff;
    } else {
        *Temp = (_WORD)((Color0->R + Color1->R) / 2);
        Color2->R = (BYTE)*Temp;
        *Temp = (_WORD)((Color0->G + Color1->G) / 2);
        Color2->G = (BYTE)*Temp;
        *Temp = (_WORD)((Color0->B + Color1->B) / 2);
        Color2->B = (BYTE)*Temp;
        Color2->A = 0xff;
        Color3->R = 0;
        Color3->G = 0xff;
        Color3->B = 0xff;
        Color3->A = 0;
    }
}

// Writes the colours of a block into the picture. The name is invented.
void DecodeColorBlock(DWORD *Pixel, FDXTColorBlock *Block, INT Width, DWORD *Color0, DWORD *Color1, DWORD *Color2,
                      DWORD *Color3)
{
    DWORD Masks[4] = { 3, 12, 3 << 4, 3 << 6 };
    INT Shifts[4] = { 0, 2, 4, 6 };
    for (INT Row = 0; Row < 4; Row++, Pixel += Width - 4) {
        for (INT Column = 0; Column < 4; Column++) {
            DWORD Bits = (Block->Rows[Row] & Masks[Column]) >> Shifts[Column];
            switch (Bits) {
            case 0:
                *Pixel = *Color0;
                Pixel++;
                break;
            case 1:
                *Pixel = *Color1;
                Pixel++;
                break;
            case 2:
                *Pixel = *Color2;
                Pixel++;
                break;
            case 3:
                *Pixel = *Color3;
                Pixel++;
                break;
            default:
                GWarn->Logf(L"Your logic is jacked! bits == 0x%x\n", Bits);
                Pixel++;
                break;
            }
        }
    }
}

// Puts the opacity of a block into the picture, four bits for each pixel. The name is invented.
void DecodeAlphaBlock(DWORD *Pixel, FDXTAlphaBlock *Block, INT Width, DWORD AlphaZero)
{
    FColor8888 Color;
    Color.R = Color.G = Color.B = 0;
    for (INT Row = 0; Row < 4; Row++, Pixel += Width - 4) {
        _WORD Alpha = Block->Rows[Row];
        for (INT Column = 0; Column < 4; Column++) {
            *Pixel &= AlphaZero;
            Color.A = Alpha & 0xf;
            Color.A = Color.A | (Color.A << 4);
            *Pixel |= *(DWORD *)&Color;
            Alpha >>= 4;
            Pixel++;
        }
    }
}

// The eight values of opacity of a block, the choice of each pixel and the result. The names are invented.
extern _WORD GAlphas[8];                // 0x111fa7c8
extern BYTE GAlphaIndices[4][4];        // 0x111fa7d8
extern FColor8888 GAlphaColors[4][4];   // 0x111fa788

// Puts the opacity of a block into the picture, three bits for each pixel. The name is invented.
void DecodeBlendedAlphaBlock(DWORD *Pixel, FDXTBlendedAlphaBlock *Block, INT Width, DWORD AlphaZero)
{
    GAlphas[0] = Block->Alpha0;
    GAlphas[1] = Block->Alpha1;
    if (GAlphas[0] > GAlphas[1]) {
        GAlphas[2] = (6 * GAlphas[0] + GAlphas[1]) / 7;
        GAlphas[3] = (5 * GAlphas[0] + 2 * GAlphas[1]) / 7;
        GAlphas[4] = (4 * GAlphas[0] + 3 * GAlphas[1]) / 7;
        GAlphas[5] = (3 * GAlphas[0] + 4 * GAlphas[1]) / 7;
        GAlphas[6] = (2 * GAlphas[0] + 5 * GAlphas[1]) / 7;
        GAlphas[7] = (GAlphas[0] + 6 * GAlphas[1]) / 7;
    } else {
        GAlphas[2] = (4 * GAlphas[0] + GAlphas[1]) / 5;
        GAlphas[3] = (3 * GAlphas[0] + 2 * GAlphas[1]) / 5;
        GAlphas[4] = (2 * GAlphas[0] + 3 * GAlphas[1]) / 5;
        GAlphas[5] = (GAlphas[0] + 4 * GAlphas[1]) / 5;
        GAlphas[6] = 0;
        GAlphas[7] = 255;
    }
    DWORD Bits = *(DWORD *)&Block->Bits[0];
    GAlphaIndices[0][0] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[0][1] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[0][2] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[0][3] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[1][0] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[1][1] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[1][2] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[1][3] = (BYTE)(Bits & 7);
    Bits = *(DWORD *)&Block->Bits[3];
    GAlphaIndices[2][0] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[2][1] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[2][2] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[2][3] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[3][0] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[3][1] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[3][2] = (BYTE)(Bits & 7);
    Bits >>= 3;
    GAlphaIndices[3][3] = (BYTE)(Bits & 7);
    INT Row, Column;
    for (Row = 0; Row < 4; Row++)
        for (Column = 0; Column < 4; Column++)
            GAlphaColors[Row][Column].A = (BYTE)GAlphas[GAlphaIndices[Row][Column]];
    for (Row = 0; Row < 4; Row++, Pixel += Width - 4) {
        for (Column = 0; Column < 4; Column++) {
            *Pixel &= AlphaZero;
            *Pixel |= *(DWORD *)&GAlphaColors[Row][Column];
            Pixel++;
        }
    }
}

// FDXTImage::SaveRaw: writes the pixels to a file that is named after its height and width. The name is invented.
void FDXTImage::SaveRaw()
{
    TCHAR Name[256];
    appSprintf(Name, L"%dx%d.raw", Height, Width);
    FArchive *File = GFileManager->CreateFileWriter(Name, 0, GNull);
    File->Serialize(Pixels, Width * Height * 4);
    delete File;
}

// FDXTImage::DecompressDXT1. The name is invented; 0x1abef0 calls it for the format DXT1.
void FDXTImage::DecompressDXT1()
{
    INT BlocksX = Width / 4;
    INT BlocksY = Height / 4;
    DWORD *Base = (DWORD *)Pixels;
    FColor8888 Color0, Color1, Color2, Color3;
    _WORD Temp;
    for (INT Y = 0; Y < BlocksY; Y++) {
        FDXTColorBlock *Block = (FDXTColorBlock *)(Blocks + Y * BlocksX * 8);
        for (INT X = 0; X < BlocksX; X++, Block++) {
            GetBlockColors(Block, &Color0, &Color1, &Color2, &Color3, &Temp);
            DWORD *Pixel = (DWORD *)((BYTE *)Base + X * 16 + Y * 4 * Width * 4);
            DecodeColorBlock(Pixel, Block, Width, (DWORD *)&Color0, (DWORD *)&Color1, (DWORD *)&Color2, (DWORD *)&Color3);
        }
    }
}

// FDXTImage::DecompressDXT3. The name is invented; 0x1abef0 calls it for the format DXT3.
void FDXTImage::DecompressDXT3()
{
    INT BlocksX = Width / 4;
    INT BlocksY = Height / 4;
    DWORD *Base = (DWORD *)Pixels;
    FColor8888 Color0, Color1, Color2, Color3;
    _WORD Temp;
    Color0.A = 0;
    Color0.R = Color0.G = Color0.B = 0xff;
    DWORD AlphaZero = *(DWORD *)&Color0;
    for (INT Y = 0; Y < BlocksY; Y++) {
        FDXTColorBlock *Block = (FDXTColorBlock *)(Blocks + Y * BlocksX * 16);
        for (INT X = 0; X < BlocksX; X++, Block++) {
            FDXTAlphaBlock *AlphaBlock = (FDXTAlphaBlock *)Block;
            Block++;
            GetBlockColors(Block, &Color0, &Color1, &Color2, &Color3, &Temp);
            DWORD *Pixel = (DWORD *)((BYTE *)Base + X * 16 + Y * 4 * Width * 4);
            DecodeColorBlock(Pixel, Block, Width, (DWORD *)&Color0, (DWORD *)&Color1, (DWORD *)&Color2, (DWORD *)&Color3);
            DecodeAlphaBlock(Pixel, AlphaBlock, Width, AlphaZero);
        }
    }
}

// FDXTImage::DecompressDXT5. The name is invented; 0x1abef0 calls it for the format DXT5.
void FDXTImage::DecompressDXT5()
{
    INT BlocksX = Width / 4;
    INT BlocksY = Height / 4;
    DWORD *Base = (DWORD *)Pixels;
    FColor8888 Color0, Color1, Color2, Color3;
    _WORD Temp;
    Color0.A = 0;
    Color0.R = Color0.G = Color0.B = 0xff;
    DWORD AlphaZero = *(DWORD *)&Color0;
    for (INT Y = 0; Y < BlocksY; Y++) {
        FDXTColorBlock *Block = (FDXTColorBlock *)(Blocks + Y * BlocksX * 16);
        for (INT X = 0; X < BlocksX; X++, Block++) {
            FDXTBlendedAlphaBlock *AlphaBlock = (FDXTBlendedAlphaBlock *)Block;
            Block++;
            GetBlockColors(Block, &Color0, &Color1, &Color2, &Color3, &Temp);
            DWORD *Pixel = (DWORD *)((BYTE *)Base + X * 16 + Y * 4 * Width * 4);
            DecodeColorBlock(Pixel, Block, Width, (DWORD *)&Color0, (DWORD *)&Color1, (DWORD *)&Color2, (DWORD *)&Color3);
            DecodeBlendedAlphaBlock(Pixel, AlphaBlock, Width, AlphaZero);
        }
    }
}

// Makes the tables and the constructor of the class come out in this file. The name is invented.
FDXTImage *NewDXTImage() { return new FDXTImage; }
