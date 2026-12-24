// app_text.cpp -- the engine's text functions over the C runtime, and the temporary buffers

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <wchar.h>
#include "app_text.h"

// Whether the system knows wide characters. The name is invented.
extern UBOOL GUnicodeOS;

// appStrncpy: copies at most Count characters and always ends the text.
// The name is that of the same function in Versus.
TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT Count)
{
    wcsncpy(Dest, Src, Count);
    Dest[Count - 1] = 0;
    return Dest;
}

// appFileExists: whether a file can be opened for reading. The name is invented.
bool appFileExists(const TCHAR *FileName)
{
    FILE *File = _wfopen(FileName, L"rb");
    if (!File)
        return false;
    fclose(File);
    return true;
}

// appTimestamp: date and time of the moment. The name is that of the same function in Versus.
const TCHAR *appTimestamp()
{
    static TCHAR Result[1024];
    *Result = 0;
    if (GUnicodeOS) {
        _wstrdate(Result);
        wcscat(Result, L" ");
        _wstrtime(Result + wcslen(Result));
    } else {
        ANSICHAR Text[128] = "";
        _strdate(Text);
        wcscpy(Result, appFromAnsi(Text));
        wcscat(Result, L" ");
        _strtime(Text);
        wcscat(Result, appFromAnsi(Text));
    }
    return Result;
}

// appStrncat: adds Src as far as a buffer of MaxLen characters holds it. The name is invented after wcsncat.
TCHAR *appStrncat(TCHAR *Dest, const TCHAR *Src, INT MaxLen)
{
    INT Len = wcslen(Dest);
    TCHAR *End = Dest + Len;
    MaxLen -= Len;
    if (MaxLen > 0) {
        wcsncpy(End, Src, MaxLen);
        End[MaxLen - 1] = 0;
    }
    return Dest;
}

// appStristr: the first copy of Find in Text, capitals or not. The name is invented.
const TCHAR *appStristr(const TCHAR *Text, const TCHAR *Find)
{
    TCHAR UpperText[4096];
    TCHAR UpperFind[4096];
    wcscpy(UpperText, Text);
    _wcsupr(UpperText);
    wcscpy(UpperFind, Find);
    _wcsupr(UpperFind);
    TCHAR *Found = wcsstr(UpperText, UpperFind);
    return Found ? Text + (Found - UpperText) : 0;
}

// appStristr: the same for texts of one-byte characters. The name is invented.
const ANSICHAR *appStristr(const ANSICHAR *Text, const ANSICHAR *Find)
{
    ANSICHAR UpperText[4096];
    ANSICHAR UpperFind[4096];
    strcpy(UpperText, Text);
    _strupr(UpperText);
    strcpy(UpperFind, Find);
    _strupr(UpperFind);
    ANSICHAR *Found = strstr(UpperText, UpperFind);
    return Found ? Text + (Found - UpperText) : 0;
}

// IsFolderWritable: tries to write a file into a folder. The name is invented.
bool IsFolderWritable(const TCHAR *Folder)
{
    TCHAR FileName[256];
    appSprintf(FileName, L"%s\\temp.txt", Folder);
    FILE *File = _wfopen(FileName, L"w");
    if (!File)
        return false;
    fclose(File);
    _wunlink(FileName);
    return true;
}

// appIsPureAnsi: whether every character fits into a byte. The name is that of the same function in Versus.
UBOOL appIsPureAnsi(const TCHAR *Str)
{
    for (; *Str; Str++)
        if (*Str > 0xff)
            return 0;
    return 1;
}

// GetLastNamePart: what stands behind the colon, the last slash and the last point. The name is invented.
const TCHAR *GetLastNamePart(const TCHAR *Name)
{
    if (appStrstr(Name, L":"))
        Name = appStrstr(Name, L":") + 1;
    while (appStrstr(Name, L"/"))
        Name = appStrstr(Name, L"/") + 1;
    while (appStrstr(Name, L"."))
        Name = appStrstr(Name, L".") + 1;
    return Name;
}

// appStaticString1024: the next temporary buffer. The name is that of the same function in Versus.
TCHAR *appStaticString1024()
{
    TCHAR *Result = GStaticStrings[GStaticStringIndex++ & 255];
    *Result = 0;
    return Result;
}

// appAnsiStaticString1024: the next temporary buffer, for one-byte characters.
// The name is that of the same function in Versus.
ANSICHAR *appAnsiStaticString1024()
{
    TCHAR *Result = GStaticStrings[GStaticStringIndex++ & 255];
    *Result = 0;
    return (ANSICHAR *)Result;
}

// appStrfind: the first copy of Find that begins a word, capitals or not.
// The name is that of the same function in Versus.
const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find)
{
    UBOOL InWord = 0;
    TCHAR First = *Find >= 'a' && *Find <= 'z' ? *Find + 'A' - 'a' : *Find;
    INT Rest = appStrlen(Find++) - 1;
    TCHAR Ch = *Text++;
    while (Ch) {
        if (Ch >= 'a' && Ch <= 'z')
            Ch += 'A' - 'a';
        if (!InWord && Ch == First && !appStrnicmp(Text, Find, Rest))
            return Text - 1;
        InWord = (Ch >= 'A' && Ch <= 'Z') || (Ch >= '0' && Ch <= '9');
        Ch = *Text++;
    }
    return 0;
}

// appSpc: a text of Num blanks. The name is that of the same function in Versus.
const TCHAR *appSpc(INT Num)
{
    static TCHAR Blanks[1024];
    static INT OldNum = -1;
    if (Num != OldNum) {
        for (OldNum = 0; OldNum < Num; OldNum++)
            Blanks[OldNum] = ' ';
        Blanks[Num] = 0;
    }
    return Blanks;
}

// appTrimSpaces: cuts the blanks at the end of a text. The name is invented.
void appTrimSpaces(ANSICHAR *Text)
{
    INT Last = 0;
    while (Text[Last] && Last < 1024)
        Last++;
    if (Last > 0)
        Last--;
    while (Text[Last] == ' ' && Last > 0)
        Text[Last--] = 0;
}

// LocalizeProgress: a text of the section Progress. The name is that of the same function in Versus.
const TCHAR *LocalizeProgress(const TCHAR *Key, const TCHAR *Package, const TCHAR *LangExt)
{
    return Localize(L"Progress", Key, Package, LangExt, 0, 0);
}

// LocalizeQuery: a text of the section Query. The name is that of the same function in Versus.
const TCHAR *LocalizeQuery(const TCHAR *Key, const TCHAR *Package, const TCHAR *LangExt)
{
    return Localize(L"Query", Key, Package, LangExt, 0, 0);
}

// LocalizeGeneral: a text of the section General. The name is that of the same function in Versus.
const TCHAR *LocalizeGeneral(const TCHAR *Key, const TCHAR *Package, const TCHAR *LangExt)
{
    return Localize(L"General", Key, Package, LangExt, 0, 0);
}

// appToAnsi: a text in one-byte characters. The name is that of the same function in Versus.
const ANSICHAR *appToAnsi(const TCHAR *Str)
{
    if (!Str)
        return 0;
    ANSICHAR *Result = appAnsiStaticString1024();
    INT Count;
    for (Count = 0; Count < 1023; Count++) {
        if (!Str[Count])
            break;
        Result[Count] = Str[Count] < 0x100 ? Str[Count] : 0x7f;
    }
    Result[Count] = 0;
    return Result;
}

// appFromAnsi: a text of one-byte characters in wide ones.
// The name is that of the same function in Versus.
TCHAR *appFromAnsi(const ANSICHAR *Str)
{
    if (!Str)
        return 0;
    TCHAR *Result = appStaticString1024();
    INT Count;
    for (Count = 0; Count < 1023; Count++) {
        if (!Str[Count])
            break;
        Result[Count] = (BYTE)Str[Count];
    }
    Result[Count] = 0;
    return Result;
}
