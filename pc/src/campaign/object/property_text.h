// property_text.h -- the texts of property values: flags and the reader of one token
#ifndef CAMPAIGN_OBJECT_PROPERTY_TEXT_H
#define CAMPAIGN_OBJECT_PROPERTY_TEXT_H

#include "../../unreal_types.h"

// The PortFlags of UProperty::ExportText and ImportText
enum {
    PPF_Localized = 1,      // True and False in the language of the game
    PPF_Delimited = 2       // inside an array or a structure: strings and names stand in quotation marks
};

enum { TOKEN_SIZE = 1024 };

// 0x3e9d70. Reads a quoted string or a word, with dots if DottedNames is set. The result is the text behind it,
// or 0 when it is too long or its closing quotation mark is missing.
const TCHAR *ReadToken(const TCHAR *Buffer, TCHAR *String, INT MaxLength, UBOOL DottedNames);

#endif // CAMPAIGN_OBJECT_PROPERTY_TEXT_H
