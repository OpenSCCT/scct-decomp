// block_codec.h -- D3DX 9: the pixel formats that hold several pixels in one unit (cd3dxcodec.obj)
//
// The names of the classes follow the pattern of the library's own CD3DXCodec_R8G8B8 and are invented,
// like those of the members.
#ifndef CAMPAIGN_LIB_D3DX_BLOCK_CODEC_H
#define CAMPAIGN_LIB_D3DX_BLOCK_CODEC_H

#include "../../core/windows_com.h"
#include "pixel_codec.h"

// The formats whose number is made of four characters.
enum FourCharacterFormat {
    FORMAT_DXT1 = 0x31545844,
    FORMAT_DXT2 = 0x32545844,
    FORMAT_YUY2 = 0x32595559,
    FORMAT_DXT3 = 0x33545844,
    FORMAT_DXT4 = 0x34545844,
    FORMAT_DXT5 = 0x35545844,
    FORMAT_AL16 = 0x36314c41,
    FORMAT_R16 = 0x36315220,
    FORMAT_GRGB = 0x42475247,
    FORMAT_RGBG = 0x47424752,
    FORMAT_UYVY = 0x59565955
};

// CD3DXCodec_YUV: two pixels in 32 bits that share a part of the colour. One row is kept as colours and
// written back when another one is wanted.
class CD3DXCodec_YUV : public CD3DXCodec {
public:
    CD3DXCodec_YUV(D3DX_BLT *blt);
    virtual ~CD3DXCodec_YUV();

    virtual void Decode(UINT row, UINT slice, D3DXCOLOR *colors);
    virtual void Encode(UINT row, UINT slice, D3DXCOLOR *colors);

    HRESULT Commit();
    HRESULT Fetch(UINT row, UINT slice, BOOL read);

    D3DXCOLOR *m_kept;
    D3DBOX m_keptBox;
    UINT m_keptWidth;
    BOOL m_changed;
    BOOL m_valid;
    int m_shiftOwn;
    int m_shiftShared;
};

// One row of blocks that waits until all of its four rows of pixels are written.
struct D3DXBlockRow {
    DWORD written;
    D3DXCOLOR *colors;
};

// CD3DXCodec_DXT: blocks of four by four pixels.
class CD3DXCodec_DXT : public CD3DXCodec {
public:
    CD3DXCodec_DXT(D3DX_BLT *blt);
    virtual ~CD3DXCodec_DXT();

    virtual void Decode(UINT row, UINT slice, D3DXCOLOR *colors);
    virtual void Encode(UINT row, UINT slice, D3DXCOLOR *colors);
    virtual void EncodeColorKey();

    FLOAT m_alphaScale;
    FLOAT m_alphaStep;
    UINT m_blockBytes;
    HRESULT(__stdcall *m_decodeBlock)(D3DXCOLOR *colors, const BYTE *block);
    HRESULT(__stdcall *m_encodeBlock)(BYTE *block, const D3DXCOLOR *colors);
    D3DBOX m_size;
    D3DBOX m_blockSize;
    D3DBOX m_blockBox;
    UINT m_blocksWide;
    UINT m_blocksHigh;
    UINT m_blocksDeep;
    UINT m_decodedRow;
    UINT m_decodedSlice;
    D3DXCOLOR *m_decoded;
    UINT m_openRows;
    D3DXBlockRow *m_rows;
};

// CD3DXCodec_UYVY: the shared part comes first.
class CD3DXCodec_UYVY : public CD3DXCodec_YUV {
public:
    CD3DXCodec_UYVY(D3DX_BLT *blt);
};

// CD3DXCodec_GRGB: the shared part, red and blue, comes second.
class CD3DXCodec_GRGB : public CD3DXCodec_YUV {
public:
    CD3DXCodec_GRGB(D3DX_BLT *blt);
};

// CD3DXCodec_YUY2: the shared part comes second.
class CD3DXCodec_YUY2 : public CD3DXCodec_YUV {
public:
    CD3DXCodec_YUY2(D3DX_BLT *blt);
};

// CD3DXCodec_RGBG: the shared part, red and blue, comes first.
class CD3DXCodec_RGBG : public CD3DXCodec_YUV {
public:
    CD3DXCodec_RGBG(D3DX_BLT *blt);
};

// CD3DXCodec_DXT1: blocks of eight bytes.
class CD3DXCodec_DXT1 : public CD3DXCodec_DXT {
public:
    CD3DXCodec_DXT1(D3DX_BLT *blt);
};

// CD3DXCodec_DXT2: alpha in four bits, colours multiplied with it.
class CD3DXCodec_DXT2 : public CD3DXCodec_DXT {
public:
    CD3DXCodec_DXT2(D3DX_BLT *blt);
};

// CD3DXCodec_DXT3: alpha in four bits.
class CD3DXCodec_DXT3 : public CD3DXCodec_DXT {
public:
    CD3DXCodec_DXT3(D3DX_BLT *blt);
};

// CD3DXCodec_DXT4: interpolated alpha, colours multiplied with it.
class CD3DXCodec_DXT4 : public CD3DXCodec_DXT {
public:
    CD3DXCodec_DXT4(D3DX_BLT *blt);
};

// CD3DXCodec_DXT5: interpolated alpha.
class CD3DXCodec_DXT5 : public CD3DXCodec_DXT {
public:
    CD3DXCodec_DXT5(D3DX_BLT *blt);
};

// Block coders of the texture formats, in the block compression file.
HRESULT __stdcall DecodeBlockDXT1(D3DXCOLOR *colors, const BYTE *block);
HRESULT __stdcall DecodeBlockDXT2(D3DXCOLOR *colors, const BYTE *block);
HRESULT __stdcall DecodeBlockDXT3(D3DXCOLOR *colors, const BYTE *block);
HRESULT __stdcall DecodeBlockDXT4(D3DXCOLOR *colors, const BYTE *block);
HRESULT __stdcall DecodeBlockDXT5(D3DXCOLOR *colors, const BYTE *block);
HRESULT __stdcall EncodeBlockDXT1(BYTE *block, const D3DXCOLOR *colors);
HRESULT __stdcall EncodeBlockDXT2(BYTE *block, const D3DXCOLOR *colors);
HRESULT __stdcall EncodeBlockDXT3(BYTE *block, const D3DXCOLOR *colors);
HRESULT __stdcall EncodeBlockDXT4(BYTE *block, const D3DXCOLOR *colors);
HRESULT __stdcall EncodeBlockDXT5(BYTE *block, const D3DXCOLOR *colors);

// CreateCodec: makes the codec for the format of one side of a copy, or gives 0 for an unknown format.
// The name is invented.
CD3DXCodec *__stdcall CreateCodec(D3DX_BLT *blt);

#endif
