// parse_strings.cpp -- the parse functions that give their result as a string of any length
#include "app_text.h"
#include "containers.h"

// Parse: the text behind Match as a string. The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value)
{
    TCHAR Text[4096] = L"";
    if (Parse(Stream, Match, Text, ARRAY_COUNT(Text))) {
        Value = Text;
        return 1;
    }
    return 0;
}

// Parse: a number of 64 bits without a sign. The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, unsigned __int64 &Value)
{
    return Parse(Stream, Match, *(__int64 *)&Value);
}

// ParseToken: the next word as a string. The name is that of the same function in Versus.
UBOOL ParseToken(const TCHAR *&Str, FString &Arg, UBOOL UseEscape)
{
    TCHAR Buffer[1024];
    if (ParseToken(Str, Buffer, ARRAY_COUNT(Buffer), UseEscape)) {
        Arg = Buffer;
        return 1;
    }
    return 0;
}

// ParseLine: the next line as a string. The name is that of the same function in Versus.
UBOOL ParseLine(const TCHAR **Stream, FString &Result, UBOOL Exact)
{
    TCHAR Text[4096] = L"";
    UBOOL Success = ParseLine(Stream, Text, ARRAY_COUNT(Text), Exact);
    Result = Text;
    return Success;
}

// ParseToken: the next word as the result. The name is that of the same function in Versus.
FString ParseToken(const TCHAR *&Str, UBOOL UseEscape)
{
    TCHAR Buffer[1024];
    if (ParseToken(Str, Buffer, ARRAY_COUNT(Buffer), UseEscape))
        return Buffer;
    else
        return L"";
}
