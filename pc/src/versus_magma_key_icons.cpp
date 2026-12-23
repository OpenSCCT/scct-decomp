// versus_magma_key_icons.cpp -- where the picture of each menu key lies in the icon texture
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_magma_font.h"

// FMagmaFont::FindIcon
// Gives the place and the size of a key's picture; false for a character that has none.
UBOOL FMagmaFont::FindIcon(TCHAR Code, INT &U, INT &V, FLOAT &XL, FLOAT &YL)
{
    XL = 32.0f;
    YL = 32.0f;
    switch (Code) {
    case '2':
        U = 0;
        V = 0;
        break;
    case '4':
        U = 0;
        V = 32;
        break;
    case '8':
        U = 32;
        V = 32;
        break;
    case '6':
        U = 32;
        V = 0;
        break;
    case '1':
        U = 64;
        V = 32;
        break;
    case '3':
        U = 96;
        V = 32;
        break;
    case 'P':
        U = 64;
        V = 64;
        break;
    case 'M':
        U = 96;
        V = 64;
        break;
    case 'N':
        U = 64;
        V = 96;
        break;
    case 'L':
        U = 96;
        V = 96;
        break;
    case '7':
        U = 96;
        V = 0;
        break;
    case '9':
        U = 64;
        V = 0;
        break;
    case '5':
        U = 128;
        V = 64;
        XL = 64.0f;
        YL = 32.0f;
        break;
    case '0':
        U = 192;
        V = 64;
        XL = 40.0f;
        YL = 32.0f;
        break;
    case 'Q':
        U = 192;
        V = 32;
        break;
    case 'S':
        U = 192;
        V = 0;
        break;
    case 'U':
        U = 128;
        V = 32;
        break;
    case 'D':
        U = 128;
        V = 0;
        break;
    case 'R':
        U = 0;
        V = 64;
        break;
    case 'K':
        U = 64;
        V = 96;
        break;
    case 'E':
        U = 0;
        V = 96;
        break;
    case 'B':
        U = 32;
        V = 96;
        break;
    case 'O':
        U = 96;
        V = 96;
        break;
    case 'A':
        U = 160;
        V = 96;
        break;
    case 'Z':
        U = 128;
        V = 96;
        break;
    default:
        return 0;
    }
    return 1;
}
