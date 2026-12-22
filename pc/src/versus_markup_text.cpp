// versus_markup_text.cpp -- entity decoding of the Magma library's XML parser (CMarkup)

#include "versus_markup.h"

#include <string.h>

// The five entities x_TextFromDoc decodes, kept in the image's data: what each stands for
// ("<&>'\""), its name without the ampersand ("lt;", "amp;", "gt;", "apos;", "quot;") and the
// length of that name (3, 4, 3, 5, 5).
extern const char *szEntityChars;
extern const char *szEntityNames[5];
extern int nEntityLengths[5];

// CMarkup::x_TextFromDoc: document text between two positions with its entities decoded.
MagmaString CMarkup::x_TextFromDoc(unsigned int nLeft, unsigned int nRight)
{
    MagmaString csText("");
    try {
        csText.reserve(nRight - nLeft + 1);
        const char *szDoc = m_csDoc.c_str();
        unsigned int nChar = nLeft;
        char cChar = szDoc[nChar];
        for (; nChar <= nRight; ++nChar) {
            if (cChar == '&') {
                for (int i = 0; i < 5; ++i) {
                    if (nChar <= nRight - nEntityLengths[i]
                        && strncmp(szEntityNames[i], &szDoc[nChar + 1], nEntityLengths[i]) == 0) {
                        cChar = szEntityChars[i];
                        nChar += nEntityLengths[i];
                        break;
                    }
                }
            }
            csText += cChar;
            cChar = szDoc[nChar + 1];
        }
    } catch (...) {
        csText = "";
    }
    return csText;
}
