// online_client_key_texts.cpp -- bytes of the CD key as hexadecimal digits, and back
//
// All names are invented.
#include "online_client_keys.h"
#include "../core/fstring_split_into.h"
#include <stdio.h>

// COnlineClient::MakeHexString: writes bytes as digits.
FString COnlineClient::MakeHexString(const BYTE *Bytes, INT Count)
{
    FString Result;
    INT Size = Count * 2 + 1;
    char *Text = (char *)GMalloc->Malloc(Size, L"GameService");
    appMemset(Text, 0, Size);
    for (INT i = 0; i < Count; i++) {
        if (Bytes[i] >= 0x10) {
            sprintf(Text, "%s%2x", Text, Bytes[i]);
        } else {
            sprintf(Text, "%s0%x", Text, Bytes[i]);
        }
    }
    Result = appFromAnsi(Text);
    GMalloc->Free(Text);
    return Result;
}


// COnlineClient::ParseHexString: reads bytes from digits.
void COnlineClient::ParseHexString(FString Text, BYTE *Bytes)
{
    INT i = 0;
    *(DWORD *)Bytes = 0;
    INT Count = Min(Text.Len(), 254);
    Count >>= 1;
    FString Digit;
    while (i < Count) {
        Digit = Text.Mid(i * 2, 1);
        INT High = ParseHexDigit(*Digit);
        Digit = Text.Mid(i * 2 + 1, 1);
        Bytes[i] = (BYTE)((High << 4) + ParseHexDigit(*Digit));
        i++;
    }
}
