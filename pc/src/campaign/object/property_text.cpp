// property_text.cpp -- ReadToken: one token of the text of a property value
#include "property_text.h"
#include "object.h"
#include "../core/feedback_context.h"

inline UBOOL IsDigit(TCHAR C)
{
    return C >= '0' && C <= '9';
}

inline UBOOL IsAlpha(TCHAR C)
{
    return (C >= 'a' && C <= 'z') || (C >= 'A' && C <= 'Z');
}

inline UBOOL IsAlnum(TCHAR C)
{
    return IsAlpha(C) || (C >= '0' && C <= '9');
}

// The value of a hexadecimal digit, 0 for anything else
inline INT HexDigit(TCHAR C)
{
    if (C >= '0' && C <= '9')
        return C - '0';
    else if (C >= 'a' && C <= 'f')
        return C - 'a' + 10;
    else if (C >= 'A' && C <= 'F')
        return C - 'A' + 10;
    else
        return 0;
}

// ReadToken, 0x3e9d70. The next token of a property text. \\ in a quoted string is a backslash, \ with two
// hexadecimal digits any other character.
const TCHAR *ReadToken(const TCHAR *Buffer, TCHAR *String, INT MaxLength, UBOOL DottedNames)
{
    INT Count = 0;
    if (*Buffer == '"') {
        Buffer++;
        while (*Buffer && *Buffer != '"' && *Buffer != 13 && *Buffer != 10 && Count < MaxLength - 1) {
            if (*Buffer != '\\') {
                String[Count++] = *Buffer++;
            } else if (*++Buffer == '\\') {
                String[Count++] = *Buffer++;
            } else {
                String[Count++] = HexDigit(Buffer[0]) * 16 + HexDigit(Buffer[1]);
                Buffer += 2;
            }
        }
        if (Count == MaxLength - 1)
            return 0;
        if (*Buffer++ != '"') {
            GWarn->Logf(NAME_Warning, L"ReadToken: Bad quoted string");
            return 0;
        }
    } else if (IsAlnum(*Buffer)) {
        while ((IsAlnum(*Buffer) || *Buffer == '_' || *Buffer == '-' || (DottedNames && *Buffer == '.'))
               && Count < MaxLength - 1)
            String[Count++] = *Buffer++;
        if (Count == MaxLength - 1)
            return 0;
    } else {
        String[Count++] = *Buffer;
    }
    String[Count] = 0;
    return Buffer;
}
