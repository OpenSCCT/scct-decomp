// text_conversion.h -- text between UTF-16 and the Windows code page for the Quazal Net-Z library
#ifndef CAMPAIGN_QUAZAL_TEXT_CONVERSION_H
#define CAMPAIGN_QUAZAL_TEXT_CONVERSION_H

namespace Quazal {

// The names are invented.
void NarrowToWide(const char *text, wchar_t *wide, unsigned int capacity);      // 0x4bd810
void WideToNarrow(const wchar_t *text, char *narrow, unsigned int capacity);    // 0x4bd830
void CopyFromWide(const wchar_t *text, wchar_t *copy, unsigned int capacity);   // 0x4bd850
void CopyToWide(const wchar_t *text, wchar_t *copy, unsigned int capacity);     // 0x4bd870
bool BytesToHex(unsigned int size, const unsigned char *bytes, wchar_t *text, unsigned int capacity);   // 0x4bd890
bool HexToBytes(const wchar_t *text, unsigned char *bytes, unsigned int capacity);                      // 0x4bd900

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_TEXT_CONVERSION_H
