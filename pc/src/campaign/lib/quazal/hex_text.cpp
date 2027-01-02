// hex_text.cpp -- bytes as text with two digits each, for the addresses of stations
#include <wchar.h>

namespace Quazal {

// WriteHexText -- writes the bytes as text when there is enough room. The name is invented.
bool WriteHexText(const unsigned char *data, unsigned int size, wchar_t *text, unsigned int room)
{
    wchar_t *digit = text;
    if (room >= size * 2 + 1) {
        for (unsigned int i = 0; i < size; i++) {
            unsigned char high = data[i] >> 4;
            unsigned char low = data[i] & 0xf;
            *digit++ = high < 10 ? high + L'0' : high + L'A' - 10;
            *digit++ = low < 10 ? low + L'0' : low + L'A' - 10;
        }
        *digit = 0;
        return true;
    }
    return false;
}

// ReadHexText -- reads the bytes back when there is enough room. The name is invented.
bool ReadHexText(const wchar_t *text, unsigned char *data, unsigned int room)
{
    unsigned int size = wcslen(text) / 2;
    if (room >= size) {
        for (unsigned int i = 0; i < size; i++) {
            unsigned char high = *text <= L'9' ? *text - L'0' : *text - L'A' + 10;
            text++;
            unsigned char low = *text <= L'9' ? *text - L'0' : *text - L'A' + 10;
            text++;
            data[i] = (high << 4) | low;
        }
        return true;
    }
    return false;
}

} // namespace Quazal
