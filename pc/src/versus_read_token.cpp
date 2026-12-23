// versus_read_token.cpp -- the token reader of the property text parsers
#include "versus_build.h"
#include "versus_native_class_init.h"
#include "versus_output_device.h"
#include "versus_core_feedback_context.h"

enum { TEXT_Marker = 0xa7 };        // the section sign that opens an object's "(index)" mark

// Copies a marker, from the section sign to the closing parenthesis, when the text has one here.
__declspec(noinline) const TCHAR *CopyMarker(const TCHAR *Buffer, TCHAR *String, INT &Count, INT MaxLen)
{
    if (*Buffer == TEXT_Marker) {
        do
            String[Count++] = *Buffer++;
        while (*Buffer != ')');
        String[Count++] = *Buffer++;
    }
    return Buffer;
}

// FAKEMATCH: the same CopyMarker, which the original link expanded inside loops only.
inline const TCHAR *CopyMarkerInline(const TCHAR *Buffer, TCHAR *String, INT &Count, INT MaxLen)
{
    if (*Buffer == TEXT_Marker) {
        do
            String[Count++] = *Buffer++;
        while (*Buffer != ')');
        String[Count++] = *Buffer++;
    }
    return Buffer;
}

inline INT HexDigit(TCHAR C)
{
    if (C >= '0' && C <= '9')
        return C - '0';
    else if (C >= 'a' && C <= 'f')
        return C + 10 - 'a';
    else if (C >= 'A' && C <= 'F')
        return C + 10 - 'A';
    else
        return 0;
}

inline UBOOL IsAlnum(TCHAR C)
{
    return (C >= 'a' && C <= 'z') || (C >= 'A' && C <= 'Z') || (C >= '0' && C <= '9');
}

// ReadToken: a quoted string with its escapes, a name, or a single character. Returns the text
// after it, or 0 when the token is malformed or too long.
const TCHAR *ReadToken(const TCHAR *Buffer, TCHAR *String, INT MaxLen, UBOOL DottedNames)
{
    INT Count = 0;
    if (*Buffer == '"') {
        Buffer++;
        Buffer = CopyMarker(Buffer, String, Count, MaxLen);
        while (*Buffer && *Buffer != '"' && *Buffer != 13 && *Buffer != 10 && Count < MaxLen - 1) {
            if (*Buffer != '\\') {
                String[Count++] = *Buffer++;
            } else if (*++Buffer == '\\') {
                String[Count++] = *Buffer++;
            } else {
                String[Count++] = HexDigit(Buffer[0]) * 16 + HexDigit(Buffer[1]);
                Buffer += 2;
            }
            Buffer = CopyMarkerInline(Buffer, String, Count, MaxLen);
        }
        if (Count == MaxLen - 1)
            return 0;
        if (*Buffer++ != '"') {
            GWarn->Logf(NAME_Warning, L"ReadToken: Bad quoted string");
            return 0;
        }
    } else if (IsAlnum(*Buffer) || *Buffer == TEXT_Marker) {
        Buffer = CopyMarker(Buffer, String, Count, MaxLen);
        while ((IsAlnum(*Buffer) || *Buffer == '_' || *Buffer == '-'
                || (DottedNames && *Buffer == '.'))
               && Count < MaxLen - 1) {
            String[Count++] = *Buffer++;
            Buffer = CopyMarkerInline(Buffer, String, Count, MaxLen);
        }
        if (Count == MaxLen - 1)
            return 0;
    } else {
        String[0] = *Buffer;
        Count = 1;
    }
    Buffer = CopyMarker(Buffer, String, Count, MaxLen);
    String[Count] = 0;
    return Buffer;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ReadToken(const TCHAR *Buffer, TCHAR *String, INT MaxLen, UBOOL DottedNames)
{
    Escape(&GWarn);
    Escape((void *)ReadToken(Buffer, String, MaxLen, DottedNames));
    Escape((void *)ReadToken(Buffer + 1, String + 1, 1024, 0));
}
