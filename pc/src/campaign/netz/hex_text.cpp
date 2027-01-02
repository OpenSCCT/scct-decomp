// hex_text.cpp -- bytes as text of hexadecimal numbers, and back
#include <stdio.h>
#include <string.h>

#include "../core/compiled_out_check.h"
#include "../core/containers.h"

// ReadBytes (0x5cf00): takes bytes from a text that FormatBytes has made. The name is invented.
void ReadBytes(DWORD *Dest, DWORD Size, const FString &Text)
{
    if (Text.Len()) {
        TCHAR Buffer[0x400];
        appStrncpy(Buffer, *Text, 0x400);
        TCHAR *Part = (TCHAR *)appStrstr(Buffer, L".");
        if (Part) {
            *Part = 0;
            DWORD TextSize;
            swscanf(Buffer, L"%X", &TextSize);
            if (TextSize == Size) {
                INT Words = Size / 4;
                DWORD Value;
                Part++;
                for (INT i = 0; i < Words; i++) {
                    TCHAR *End = (TCHAR *)appStrstr(Part, L".");
                    if (End)
                        *End = 0;
                    swscanf(Part, L"%X", &Value);
                    *Dest++ = Value;
                    Part = End + 1;
                }
                INT Rest = Size - Words * 4;
                if (Rest) {
                    TCHAR *End = (TCHAR *)appStrstr(Part, L".");
                    if (End)
                        *End = 0;
                    swscanf(Part, L"%X", &Value);
                    memcpy(Dest, &Value, Rest);
                }
            }
        }
    }
}

// FString::operator+= -- appends a text, as core/fstring.cpp has it
inline FString &FString::operator+=(const TCHAR *Str)
{
    INT OldNum = ArrayNum;
    if (OldNum) {
        Add(appStrlen(Str));
        appStrcpy(&(*this)(OldNum - 1), Str);
    } else if (*Str) {
        Add(appStrlen(Str) + 1);
        appStrcpy(&(*this)(0), Str);
    }
    return *this;
}

// FormatBytes (0x5fc80): writes bytes as a text: their number, and then every four of them. The
// name is invented.
void FormatBytes(const void *Data, DWORD Size, FString &Text)
{
    Text = FString::Printf(L"%X", Size);
    const BYTE *Byte = (const BYTE *)Data;
    INT Words = Size / 4;
    for (INT i = 0; i < Words; i++) {
        check(Byte);
        Text += *FString::Printf(L".%X", *(const DWORD *)Byte);
        Byte += 4;
    }
    INT Rest = Size - Words * 4;
    if (Rest) {
        DWORD Value = 0;
        for (INT i = 0; i < Rest; i++)
            Value |= *Byte++ << (i * 8);
        Text += *FString::Printf(L".%X", Value);
    }
}
