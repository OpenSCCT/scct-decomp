// versus_magma_key_icons.cpp -- where the picture of each menu key lies in the icon texture
#include "versus_build.h"
#include "unreal_types.h"

// Invented name: the font class whose vtable at 0x10c0328c holds this function in slot 2.
class MagmaKeyFont {
public:
    virtual UBOOL GetKeyIcon(TCHAR Key, INT *Left, INT *Top, FLOAT *Width, FLOAT *Height);
};

// MagmaKeyFont::GetKeyIcon
// Gives the place and the size of a key's picture; false for a character that has none.
UBOOL MagmaKeyFont::GetKeyIcon(TCHAR Key, INT *Left, INT *Top, FLOAT *Width, FLOAT *Height)
{
    *Width = 32.0f;
    *Height = 32.0f;
    switch (Key) {
    case '2':
        *Left = 0;
        *Top = 0;
        break;
    case '4':
        *Left = 0;
        *Top = 32;
        break;
    case '8':
        *Left = 32;
        *Top = 32;
        break;
    case '6':
        *Left = 32;
        *Top = 0;
        break;
    case '1':
        *Left = 64;
        *Top = 32;
        break;
    case '3':
        *Left = 96;
        *Top = 32;
        break;
    case 'P':
        *Left = 64;
        *Top = 64;
        break;
    case 'M':
        *Left = 96;
        *Top = 64;
        break;
    case 'N':
        *Left = 64;
        *Top = 96;
        break;
    case 'L':
        *Left = 96;
        *Top = 96;
        break;
    case '7':
        *Left = 96;
        *Top = 0;
        break;
    case '9':
        *Left = 64;
        *Top = 0;
        break;
    case '5':
        *Left = 128;
        *Top = 64;
        *Width = 64.0f;
        *Height = 32.0f;
        break;
    case '0':
        *Left = 192;
        *Top = 64;
        *Width = 40.0f;
        *Height = 32.0f;
        break;
    case 'Q':
        *Left = 192;
        *Top = 32;
        break;
    case 'S':
        *Left = 192;
        *Top = 0;
        break;
    case 'U':
        *Left = 128;
        *Top = 32;
        break;
    case 'D':
        *Left = 128;
        *Top = 0;
        break;
    case 'R':
        *Left = 0;
        *Top = 64;
        break;
    case 'K':
        *Left = 64;
        *Top = 96;
        break;
    case 'E':
        *Left = 0;
        *Top = 96;
        break;
    case 'B':
        *Left = 32;
        *Top = 96;
        break;
    case 'O':
        *Left = 96;
        *Top = 96;
        break;
    case 'A':
        *Left = 160;
        *Top = 96;
        break;
    case 'Z':
        *Left = 128;
        *Top = 96;
        break;
    default:
        return 0;
    }
    return 1;
}
