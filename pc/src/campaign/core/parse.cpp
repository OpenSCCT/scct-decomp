// parse.cpp -- reading values, words and lines out of command text

#include <stdlib.h>
#include "app_text.h"
#include "containers.h"
#include "guid.h"
#include "../object/name.h"
#include "../object/object.h"

// Parse: the text behind Match, in quotes or up to the next blank, comma or end of line.
// The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen)
{
    const TCHAR *Found = appStrfind(Stream, Match);
    if (Found) {
        const TCHAR *Start = Found + appStrlen(Match);
        if (*Start == '\"') {
            appStrncpy(Value, Start + 1, MaxLen);
            Value[MaxLen - 1] = 0;
            TCHAR *End = (TCHAR *)appStrstr(Value, L"\"");
            if (End)
                *End = 0;
        } else {
            appStrncpy(Value, Start, MaxLen);
            Value[MaxLen - 1] = 0;
            TCHAR *End;
            if ((End = (TCHAR *)appStrstr(Value, L" ")) != 0)
                *End = 0;
            if ((End = (TCHAR *)appStrstr(Value, L"\r")) != 0)
                *End = 0;
            if ((End = (TCHAR *)appStrstr(Value, L"\n")) != 0)
                *End = 0;
            if ((End = (TCHAR *)appStrstr(Value, L"\t")) != 0)
                *End = 0;
            if ((End = (TCHAR *)appStrstr(Value, L",")) != 0)
                *End = 0;
        }
        return 1;
    }
    return 0;
}

// Parse: a whole number of 64 bits.
// The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, __int64 &Value)
{
    TCHAR Text[4096] = L"";
    if (Parse(Stream, Match, Text, ARRAY_COUNT(Text))) {
        Value = 0;
        UBOOL Negative = Text[0] == '-';
        TCHAR *Digit = Text + Negative;
        while (*Digit >= '0' && *Digit <= '9')
            Value = Value * 10 + *Digit++ - '0';
        if (Negative)
            Value = -Value;
        return 1;
    }
    return 0;
}

// ParseObject: an object by its name; NONE stands for no object.
// The name is that of the same function in Versus.
UBOOL ParseObject(const TCHAR *Stream, const TCHAR *Match, UClass *Type, UObject *&Value, UObject *Outer)
{
    TCHAR Text[256];
    if (!Parse(Stream, Match, Text, ARRAY_COUNT(Text))) {
        return 0;
    } else if (appStricmp(Text, L"NONE") == 0) {
        Value = 0;
        return 1;
    } else {
        UObject *Object = UObject::StaticFindObject(Type, Outer, Text);
        if (!Object)
            return 0;
        Value = Object;
        return 1;
    }
}

// Parse: a name.
// The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FName &Value)
{
    TCHAR Text[100];
    if (!Parse(Stream, Match, Text, ARRAY_COUNT(Text)))
        return 0;
    Value = FName(Text);
    return 1;
}

// Parse: a DWORD.
// The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, DWORD &Value)
{
    const TCHAR *Text = appStrfind(Stream, Match);
    TCHAR *End;
    if (!Text)
        return 0;
    Value = wcstoul(Text + appStrlen(Match), &End, 10);
    return 1;
}

// Parse: a BYTE.
// The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, BYTE &Value)
{
    const TCHAR *Text = appStrfind(Stream, Match);
    if (!Text)
        return 0;
    Text += appStrlen(Match);
    Value = appAtoi(Text);
    return Value != 0 || appIsDigit(Text[0]);
}

// Parse: a signed byte.
// The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, signed char &Value)
{
    const TCHAR *Text = appStrfind(Stream, Match);
    if (!Text)
        return 0;
    Text += appStrlen(Match);
    Value = appAtoi(Text);
    return Value != 0 || appIsDigit(Text[0]);
}

// Parse: a word.
// The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, _WORD &Value)
{
    const TCHAR *Text = appStrfind(Stream, Match);
    if (!Text)
        return 0;
    Text += appStrlen(Match);
    Value = appAtoi(Text);
    return Value != 0 || appIsDigit(Text[0]);
}

// Parse: a signed word.
// The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, short &Value)
{
    const TCHAR *Text = appStrfind(Stream, Match);
    if (!Text)
        return 0;
    Text += appStrlen(Match);
    Value = appAtoi(Text);
    return Value != 0 || appIsDigit(Text[0]);
}

// Parse: a FLOAT.
// The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FLOAT &Value)
{
    const TCHAR *Text = appStrfind(Stream, Match);
    if (!Text)
        return 0;
    Value = appAtof(Text + appStrlen(Match));
    return 1;
}

// Parse: an INT.
// The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value)
{
    const TCHAR *Text = appStrfind(Stream, Match);
    if (!Text)
        return 0;
    Value = appAtoi(Text + appStrlen(Match));
    return 1;
}

// ParseUBOOL: On, True, the localized word for it, or 1; everything else is false.
// The name is that of the same function in Versus.
UBOOL ParseUBOOL(const TCHAR *Stream, const TCHAR *Match, UBOOL &Value)
{
    TCHAR Text[16];
    if (Parse(Stream, Match, Text, ARRAY_COUNT(Text))) {
        Value = appStricmp(Text, L"On") == 0 || appStricmp(Text, L"True") == 0 || appStricmp(Text, GTrue) == 0
            || appStricmp(Text, L"1") == 0;
        return 1;
    }
    return 0;
}

// Parse: a GUID, 32 hexadecimal digits.
// The name is that of the same function in Versus.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FGuid &Value)
{
    TCHAR Text[256];
    if (!Parse(Stream, Match, Text, ARRAY_COUNT(Text)))
        return 0;
    Value.A = Value.B = Value.C = Value.D = 0;
    if (appStrlen(Text) == 32) {
        TCHAR *End;
        Value.D = wcstoul(Text + 24, &End, 16);
        Text[24] = 0;
        Value.C = wcstoul(Text + 16, &End, 16);
        Text[16] = 0;
        Value.B = wcstoul(Text + 8, &End, 16);
        Text[8] = 0;
        Value.A = wcstoul(Text, &End, 16);
    }
    return 1;
}

// ParseCommand: whether the next word is Match; if it is, Stream moves behind it and the blanks that follow.
// The name is that of the same function in Versus.
UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match)
{
    while (**Stream == ' ' || **Stream == '\t')
        (*Stream)++;
    if (appStrnicmp(*Stream, Match, appStrlen(Match)) == 0) {
        *Stream += appStrlen(Match);
        if (!appIsAlnum(**Stream)) {
            while (**Stream == ' ' || **Stream == '\t')
                (*Stream)++;
            return 1;
        }
        *Stream -= appStrlen(Match);
    }
    return 0;
}

// ParseNext: moves over blanks, ends of lines and comments, which run from a semicolon to the end of the line.
// The name is invented.
void ParseNext(const TCHAR **Stream)
{
SkipJunk:
    while (**Stream == ' ' || **Stream == '\t' || **Stream == '\r' || **Stream == '\n')
        ++*Stream;
    if (**Stream == ';') {
        while (**Stream && **Stream != '\n' && **Stream != '\r')
            ++*Stream;
        goto SkipJunk;
    }
}

// ParseToken: the next word, or the text between two quotes; UseEscape lets a backslash protect the next character.
// The name is that of the same function in Versus.
UBOOL ParseToken(const TCHAR *&Str, TCHAR *Result, INT MaxLen, UBOOL UseEscape)
{
    INT Len = 0;
    while (*Str == ' ' || *Str == '\t')
        Str++;
    if (*Str == '\"') {
        Str++;
        while (*Str && *Str != '\"' && Len + 1 < MaxLen) {
            TCHAR Ch = *Str++;
            if (Ch == '\\' && UseEscape) {
                Ch = *Str++;
                if (!Ch)
                    break;
            }
            Result[Len++] = Ch;
        }
        if (*Str == '\"')
            Str++;
    } else {
        for (; *Str && *Str != ' ' && *Str != '\t'; Str++)
            if (Len + 1 < MaxLen)
                Result[Len++] = *Str;
    }
    Result[Len] = 0;
    return Len != 0;
}

// ParseLine: the next line. Unless Exact, a bar also ends it and a pair of slashes hides the rest.
// The name is that of the same function in Versus.
UBOOL ParseLine(const TCHAR **Stream, TCHAR *Result, INT MaxLen, UBOOL Exact)
{
    UBOOL GotStream = 0;
    UBOOL IsQuoted = 0;
    UBOOL Ignore = 0;

    *Result = 0;
    while (**Stream != 0 && **Stream != '\n' && **Stream != '\r' && --MaxLen > 0) {
        if (!IsQuoted && !Exact && (*Stream)[0] == '/' && (*Stream)[1] == '/')
            Ignore = 1;
        if (!IsQuoted && !Exact && **Stream == '|')
            break;
        IsQuoted = IsQuoted ^ (**Stream == '\"');
        GotStream = 1;
        if (!Ignore)
            *(Result++) = *((*Stream)++);
        else
            (*Stream)++;
    }
    if (Exact) {
        if (**Stream == '\r')
            (*Stream)++;
        if (**Stream == '\n')
            (*Stream)++;
    } else {
        while (**Stream == '\n' || **Stream == '\r' || **Stream == '|')
            (*Stream)++;
    }
    *Result = 0;
    return **Stream != 0 || GotStream;
}
