// image_ppm.cpp -- D3DX 9: images in portable pixmap files
//
// The names of the functions are invented.
#include "image.h"
#include "d3dx_error.h"
#include "pixel_formats.h"

#include <ctype.h>

// CD3DXImage::LoadPPM: reads a pixmap, whose numbers are text ("P3") or whose pixels are bytes ("P6").
HRESULT CD3DXImage::LoadPPM(const void *data, UINT size)
{
    if (size < 2) {
        return E_FAIL;
    }

    const BYTE *text = (const BYTE *)data;
    BOOL ascii;
    if ('P' == text[0] && '3' == text[1]) {
        ascii = 1;
    } else if ('P' == text[0] && '6' == text[1]) {
        ascii = 0;
    } else {
        return E_FAIL;
    }
    text += 2;
    size -= 2;

    // The numbers of the head are the width, the height and the largest value. Three more make a pixel.
    UINT field = 0;
    UINT width = 0;
    UINT largest = 255;
    DWORD *pixel;
    DWORD *end;
    while (size) {
        if (!ascii && field == 3) {
            if (largest > 255) {
                return E_FAIL;
            }
            if (size > 1 && *text == '\r') {
                text++;
                size--;
            }
            text++;
            size--;
            while (size && pixel < end) {
                *pixel = 0xff000000 | (
                    text[0] * 255 / largest) << 16 | (text[1] * 255 / largest) << 8
                         | text[2] * 255 / largest;
                pixel++;
                text += 3;
                size -= 3;
            }
            return pixel == end ? S_OK : E_FAIL;
        }

        if (isspace(*text)) {
            text++;
            size--;
        } else if (*text == '#') {
            while (size && *text != '\n') {
                text++;
                size--;
            }
            text++;
            size--;
        } else {
            UINT value = 0;
            while (size && !isspace(*text)) {
                if (!isdigit(*text)) {
                    return E_FAIL;
                }
                value = value * 10 + *text - '0';
                text++;
                size--;
            }

            switch (field) {
            case 0:
                width = value;
                if (!value) {
                    return E_FAIL;
                }
                break;
            case 1: {
                if (!value) {
                    return E_FAIL;
                }
                m_data = new BYTE[width * value * 4];
                if (!m_data) {
                    return E_OUTOFMEMORY;
                }
                pixel = (DWORD *)m_data;
                end = (DWORD *)(m_data + width * value * 4);
                m_ownsData = 1;
                m_format = D3DFMT_X8R8G8B8;
                m_rowPitch = width * 4;
                m_slicePitch = 0;
                m_width = width;
                m_height = value;
                m_depth = 1;
                break;
            }
            case 2:
                largest = value;
                if (!value) {
                    return E_FAIL;
                }
                break;
            case 3:
                if (pixel >= end) {
                    return E_FAIL;
                }
                *pixel = 0xff000000 | (value * 255 / largest) << 16;
                break;
            case 4:
                *pixel |= (value * 255 / largest) << 8;
                break;
            case 5:
                *pixel |= value * 255 / largest;
                pixel++;
                if (pixel == end) {
                    return S_OK;
                }
                field = 2;
                break;
            }
            field++;
        }
    }
    return E_FAIL;
}
