// image_png.cpp -- D3DX 9: images in PNG files, through the PNG library
//
// The names are invented, but for CD3DXImage and those of libpng.
#include "image.h"
#include "d3dx_error.h"

extern "C" {
#include "../png/png_struct.h"

#define PNG_LIBPNG_VER_STRING "1.0.5"
#define PNG_FILLER_AFTER 1
#define PNG_INFO_PLTE 0x0008
#define PNG_INFO_tRNS 0x0010

typedef int jmp_buf[16];
#define setjmp _setjmp
int __cdecl _setjmp(jmp_buf environment);
__declspec(noreturn) void __cdecl longjmp(jmp_buf environment, int value);

void *__cdecl memcpy(void *to, const void *from, size_t size);
double __cdecl pow(double base, double exponent);
#pragma intrinsic(memcpy, pow)

void png_error(png_structp png_ptr, png_const_charp message);
png_structp png_create_read_struct(png_const_charp user_png_ver, png_voidp error_ptr,
                                   png_error_ptr error_fn, png_error_ptr warn_fn);
png_infop png_create_info_struct(png_structp png_ptr);
void png_destroy_read_struct(png_structp *png_ptr_ptr, png_infop *info_ptr_ptr,
                             png_infop *end_info_ptr_ptr);
int png_sig_cmp(png_bytep sig, png_size_t start, png_size_t num_to_check);
void png_set_read_fn(png_structp png_ptr, png_voidp io_ptr, png_rw_ptr read_data_fn);
void png_read_info(png_structp png_ptr, png_infop info_ptr);
void png_read_update_info(png_structp png_ptr, png_infop info_ptr);
void png_read_image(png_structp png_ptr, png_bytepp image);
png_uint_32 png_get_valid(png_structp png_ptr, png_infop info_ptr, png_uint_32 flag);
png_uint_32 png_get_rowbytes(png_structp png_ptr, png_infop info_ptr);
png_byte png_get_channels(png_structp png_ptr, png_infop info_ptr);
png_uint_32 png_get_IHDR(png_structp png_ptr, png_infop info_ptr, png_uint_32 *width,
                         png_uint_32 *height, int *bit_depth, int *color_type, int *interlace_type,
                         int *compression_type, int *filter_type);
png_uint_32 png_get_sRGB(png_structp png_ptr, png_infop info_ptr, int *intent);
png_uint_32 png_get_gAMA(png_structp png_ptr, png_infop info_ptr, double *file_gamma);
png_uint_32 png_get_PLTE(png_structp png_ptr, png_infop info_ptr, png_colorp *palette,
                         int *num_palette);
png_uint_32 png_get_tRNS(png_structp png_ptr, png_infop info_ptr, png_bytep *trans, int *num_trans,
                         png_color_16p *trans_values);
void png_set_sRGB(png_structp png_ptr, png_infop info_ptr, int intent);
void png_set_gamma(png_structp png_ptr, double scrn_gamma, double file_gamma);
void png_set_swap(png_structp png_ptr);
void png_set_packing(png_structp png_ptr);
void png_set_gray_1_2_4_to_8(png_structp png_ptr);
void png_set_tRNS_to_alpha(png_structp png_ptr);
void png_set_bgr(png_structp png_ptr);
void png_set_filler(png_structp png_ptr, png_uint_32 filler, int filler_loc);
}

// Formats of the library itself: " R16" and "AL16".
#define D3DXFMT_R16G16B16 ((D3DFORMAT)0x36315220)
#define D3DXFMT_A16L16 ((D3DFORMAT)0x36314c41)

// What is left of a file in memory.
struct PngSource {
    const BYTE *data;
    UINT size;
};

// PngReadData: gives the library the next bytes of the file.
void __cdecl PngReadData(png_structp png, png_bytep out, png_size_t size)
{
    PngSource *source = (PngSource *)png->io_ptr;

    if (size > source->size)
        png_error(png, "read error");
    memcpy(out, source->data, size);
    source->data += size;
    source->size -= size;
}

// PngError: goes back to the function that called the library.
void __cdecl PngError(png_structp png, png_const_charp message)
{
    longjmp(png->jmpbuf, 1);
}

// PngWarning: gives the warnings of the library away.
void __cdecl PngWarning(png_structp png, png_const_charp message)
{
}

// CD3DXImage::LoadPNG: reads a PNG file into the format that lies next to that of the file.
HRESULT CD3DXImage::LoadPNG(const void *data, UINT size)
{
    HRESULT result;
    png_structp png = NULL;
    png_infop info = NULL;
    png_bytep *rows = NULL;
    PngSource source;
    png_uint_32 width;
    png_uint_32 height;
    int bitDepth;
    int colorType;
    int intent;
    double gamma;
    UINT channels;

    if (png_sig_cmp((png_bytep)data, 0, size))
        return E_FAIL;

    png = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, PngError, PngWarning);
    if (!png)
        goto outOfMemory;

    info = png_create_info_struct(png);
    if (!info)
        goto outOfMemory;

    if (setjmp(png->jmpbuf))
        goto failed;

    source.data = (const BYTE *)data;
    source.size = size;
    png_set_read_fn(png, &source, PngReadData);
    png_read_info(png, info);
    png_get_IHDR(png, info, &width, &height, &bitDepth, &colorType, NULL, NULL, NULL);

    switch (colorType) {
    case PNG_COLOR_TYPE_GRAY:
        m_format = D3DFMT_L8;
        break;
    case PNG_COLOR_TYPE_RGB:
        m_format = D3DFMT_R8G8B8;
        break;
    case PNG_COLOR_TYPE_PALETTE:
        m_format = D3DFMT_P8;
        break;
    case PNG_COLOR_TYPE_GRAY_ALPHA:
        m_format = D3DFMT_A8L8;
        break;
    case PNG_COLOR_TYPE_RGB_ALPHA:
        m_format = D3DFMT_A8R8G8B8;
        break;
    }

    if (bitDepth == 16) {
        png_set_swap(png);
        switch (m_format) {
        case D3DFMT_L8:
            m_format = D3DFMT_L16;
            break;
        case D3DFMT_R8G8B8:
            m_format = D3DXFMT_R16G16B16;
            break;
        case D3DFMT_A8L8:
            m_format = D3DXFMT_A16L16;
            break;
        case D3DFMT_A8R8G8B8:
            m_format = D3DFMT_A16B16G16R16;
            break;
        default:
            return E_FAIL;
        }
    }

    if (bitDepth < 8)
        png_set_packing(png);
    if (colorType == PNG_COLOR_TYPE_GRAY && bitDepth < 8)
        png_set_gray_1_2_4_to_8(png);

    if (png_get_sRGB(png, info, &intent))
        png_set_sRGB(png, info, intent);
    else if (png_get_gAMA(png, info, &gamma))
        png_set_gamma(png, 2.2, gamma);

    if (m_format != D3DFMT_P8 && png_get_valid(png, info, PNG_INFO_tRNS)) {
        png_set_tRNS_to_alpha(png);
        switch (m_format) {
        case D3DFMT_R8G8B8:
            m_format = D3DFMT_A8R8G8B8;
            break;
        case D3DFMT_L8:
            m_format = D3DFMT_A8L8;
            break;
        case D3DFMT_L16:
            m_format = D3DXFMT_A16L16;
            break;
        case D3DXFMT_R16G16B16:
            m_format = D3DFMT_A16B16G16R16;
            break;
        }
    }

    if (m_format == D3DFMT_R8G8B8 || m_format == D3DXFMT_R16G16B16 || m_format == D3DFMT_A8R8G8B8)
        png_set_bgr(png);

    if (m_format == D3DFMT_R8G8B8) {
        png_set_filler(png, 0xff, PNG_FILLER_AFTER);
        m_format = D3DFMT_X8R8G8B8;
    }

    png_read_update_info(png, info);

    switch (m_format) {
    case D3DFMT_P8:
        channels = 1;
        break;
    case D3DFMT_L8:
        channels = 1;
        break;
    case D3DFMT_L16:
        channels = 1;
        break;
    case D3DFMT_A8L8:
        channels = 2;
        break;
    case D3DXFMT_A16L16:
        channels = 2;
        break;
    case D3DFMT_R8G8B8:
        channels = 3;
        break;
    case D3DXFMT_R16G16B16:
        channels = 3;
        break;
    case D3DFMT_A8R8G8B8:
        channels = 4;
        break;
    case D3DFMT_X8R8G8B8:
        channels = 4;
        break;
    case D3DFMT_A16B16G16R16:
        channels = 4;
        break;
    }

    if (channels != png_get_channels(png, info))
        goto failed;

    m_width = width;
    m_height = height;
    m_depth = 1;
    m_rowPitch = png_get_rowbytes(png, info);
    m_slicePitch = 0;

    if (m_loadPixels) {
        m_data = new BYTE[m_rowPitch * height];
        if (!m_data)
            goto outOfMemory;
        m_ownsData = 1;

        rows = new png_bytep[height];
        if (!rows)
            goto outOfMemory;

        for (UINT y = 0; y < height; y++)
            rows[y] = m_data + y * m_rowPitch;

        png_read_image(png, rows);

        if (m_format == D3DFMT_P8) {
            png_colorp palette;
            png_bytep alpha;
            png_color_16p alphaColor;
            int alphaCount = 0;
            int paletteCount = 0;
            BYTE corrected[256];
            int i;

            if (png_get_valid(png, info, PNG_INFO_PLTE))
                png_get_PLTE(png, info, &palette, &paletteCount);
            if (png_get_valid(png, info, PNG_INFO_tRNS))
                png_get_tRNS(png, info, &alpha, &alphaCount, NULL);

            if (png->gamma > 1e-6 && png->screen_gamma > 1e-6) {
                double exponent = 1.0 / (png->gamma * png->screen_gamma);

                for (i = 0; i < 256; i++)
                    corrected[i] = (BYTE)(pow(i / 255.0, exponent) * 255.0 + 0.5);
            } else {
                for (i = 0; i < 256; i++)
                    corrected[i] = (BYTE)i;
            }

            m_palette = new PALETTEENTRY[256];
            if (!m_palette)
                goto outOfMemory;
            m_ownsPalette = 1;

            for (i = 0; i < alphaCount; i++) {
                m_palette[i].peRed = corrected[palette[i].red];
                m_palette[i].peGreen = corrected[palette[i].green];
                m_palette[i].peBlue = corrected[palette[i].blue];
                m_palette[i].peFlags = alpha[i];
            }
            for (; i < paletteCount; i++) {
                m_palette[i].peRed = corrected[palette[i].red];
                m_palette[i].peGreen = corrected[palette[i].green];
                m_palette[i].peBlue = corrected[palette[i].blue];
                m_palette[i].peFlags = 0xff;
            }
            for (; i < 256; i++) {
                m_palette[i].peRed = 0xff;
                m_palette[i].peGreen = 0xff;
                m_palette[i].peBlue = 0xff;
                m_palette[i].peFlags = 0xff;
            }
        }
    }

    result = S_OK;
    goto done;

outOfMemory:
    result = E_OUTOFMEMORY;
    goto done;

failed:
    result = E_FAIL;

done:
    if (png)
        png_destroy_read_struct(&png, &info, NULL);
    if (rows)
        delete[] rows;
    return result;
}
