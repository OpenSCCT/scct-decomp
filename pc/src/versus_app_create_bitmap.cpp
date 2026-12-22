// versus_app_create_bitmap.cpp -- write a screen image to the next free numbered bitmap file
#include "versus_file_manager.h"

#pragma pack(push, 1)
struct FBitmapFileHeader {
    _WORD bfType;
    DWORD bfSize;
    _WORD bfReserved1;
    _WORD bfReserved2;
    DWORD bfOffBits;
};
struct FBitmapInfoHeader {
    DWORD biSize;
    DWORD biWidth;
    DWORD biHeight;
    _WORD biPlanes;
    _WORD biBitCount;
    DWORD biCompression;
    DWORD biSizeImage;
    DWORD biXPelsPerMeter;
    DWORD biYPelsPerMeter;
    DWORD biClrUsed;
    DWORD biClrImportant;
};
#pragma pack(pop)

INT GBitmapIndex = -1;
TCHAR BitmapProbeFormat[] = L"%s%05i.bmp";
TCHAR BitmapNameFormat[] = L"%s%05i.bmp";

// appCreateBitmap
__declspec(noinline) UBOOL appCreateBitmap(const TCHAR *Pattern, INT Width, INT Height,
    DWORD *Data, FFileManager *FileManager, TCHAR *OutFilename)
{
    TCHAR File[64];
    if (GBitmapIndex == -1) {
        for (INT TestIndex = 0; TestIndex < 65536; TestIndex++) {
            appSprintf(File, BitmapProbeFormat, Pattern, TestIndex);
            if (FileManager->FileSize(File) < 0) {
                GBitmapIndex = TestIndex;
                break;
            }
        }
    }
    do {
        appSprintf(File, BitmapNameFormat, Pattern, GBitmapIndex++);
    } while (FileManager->FileSize(File) > 0);
    if (OutFilename)
        wcscpy(OutFilename, File);

    FArchive *Writer = FileManager->CreateFileWriter(File);
    if (Writer) {
        INT Padding = 4 - Width * 3 % 4;
        if (Padding == 4)
            Padding = 0;
        INT SizeImage = (Width * 3 + Padding) * Height;

        FBitmapFileHeader FileHeader;
        FileHeader.bfType = 'B' + 256 * 'M';
        FileHeader.bfSize = sizeof(FBitmapFileHeader) + sizeof(FBitmapInfoHeader) + SizeImage;
        FileHeader.bfReserved1 = 0;
        FileHeader.bfReserved2 = 0;
        FileHeader.bfOffBits = sizeof(FBitmapFileHeader) + sizeof(FBitmapInfoHeader);
        Writer->Serialize(&FileHeader, sizeof(FileHeader));

        FBitmapInfoHeader InfoHeader;
        InfoHeader.biSize = sizeof(FBitmapInfoHeader);
        InfoHeader.biWidth = Width;
        InfoHeader.biHeight = Height;
        InfoHeader.biPlanes = 1;
        InfoHeader.biBitCount = 24;
        InfoHeader.biCompression = 0;
        InfoHeader.biSizeImage = SizeImage;
        InfoHeader.biXPelsPerMeter = 0;
        InfoHeader.biYPelsPerMeter = 0;
        InfoHeader.biClrUsed = 0;
        InfoHeader.biClrImportant = 0;
        Writer->Serialize(&InfoHeader, sizeof(InfoHeader));

        BYTE Zero[3] = { 0, 0, 0 };
        for (INT i = Height - 1; i >= 0; i--) {
            for (INT j = 0; j < Width; j++)
                Writer->Serialize(&Data[i * Width + j], 3);
            if (Padding)
                Writer->Serialize(Zero, Padding);
        }
        delete Writer;
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_Bitmap(const TCHAR *Pattern, DWORD *Data, FFileManager *Files, TCHAR *Name)
{
    return appCreateBitmap(Pattern, Data[0], Data[1], Data, Files, Name)
        && appCreateBitmap(Pattern + 1, Data[2], Data[3], Data + 1, Files, 0);
}
