// url_parse.cpp -- FURL: reading an address from text
#include "../core/app_text.h"
#include "url.h"

// FindChar: appStrchr for text that may be changed. The name is invented.
inline TCHAR *FindChar(TCHAR *Text, TCHAR Ch)
{
    return (TCHAR *)appStrchr(Text, Ch);
}

// FindSeparator: the first '?' or '#' in Text, where the options or the portal of an address begin. The name is
// invented, the one of the same function in Versus.
inline TCHAR *FindSeparator(TCHAR *Text)
{
    TCHAR *Option = FindChar(Text, '?');
    TCHAR *Portal = FindChar(Text, '#');
    return Option && (!Portal || Option < Portal) ? Option : Portal;
}

// FURL::FURL: the address of a map on this machine, or of the default map.
FURL::FURL(const TCHAR *Filename)
    : Protocol(DefaultProtocol)
    , Host(DefaultHost)
    , Port(DefaultPort)
    , Map(Filename ? FString(Filename) : DefaultMap)
    , Op()
    , Portal(DefaultPortal)
    , Valid(1)
{
}

// FURL::FURL: reads TextURL. A partial or relative address takes what it leaves out from Base. Found as the
// constructor that UGameEngine calls with a base address; the same function in Versus compares the same texts.
FURL::FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type)
    : Protocol(DefaultProtocol)
    , Host(DefaultHost)
    , Port(DefaultPort)
    , Map(DefaultMap)
    , Op()
    , Portal(DefaultPortal)
    , Valid(1)
{
    TCHAR Temp[1024];
    TCHAR *URL = Temp;
    appStrncpy(Temp, TextURL, ARRAY_COUNT(Temp));

    if (Type == TRAVEL_Relative) {
        Protocol = Base->Protocol;
        Host = Base->Host;
        Map = Base->Map;
        Portal = Base->Portal;
        Port = Base->Port;
    }
    if (Type == TRAVEL_Relative || Type == TRAVEL_Partial) {
        // Options that ask for something once are not passed on.
        for (INT i = 0; i < Base->Op.Num(); i++) {
            if (appStricmp(*Base->Op(i), L"PUSH") != 0
                    && appStricmp(*Base->Op(i), L"POP") != 0
                    && appStricmp(*Base->Op(i), L"PEER") != 0
                    && appStricmp(*Base->Op(i), L"LOAD") != 0)
                new (Op) FString(Base->Op(i));
        }
    }

    while (*URL == ' ')
        URL++;

    // The options and the portal come off the end.
    TCHAR *Part = FindSeparator(URL);
    if (Part) {
        TCHAR PartChar = *Part;
        TCHAR NextChar = 0;
        *Part++ = 0;
        do {
            TCHAR *Next = FindSeparator(Part);
            if (Next) {
                NextChar = *Next;
                *Next++ = 0;
            }
            if (FindChar(Part, ' ')) {
                *this = FURL();
                Valid = 0;
                return;
            }
            if (PartChar == '?')
                AddOption(Part);
            else
                Portal = Part;
            Part = Next;
            PartChar = NextChar;
        } while (Part);
    }

    UBOOL bFarHost = 0;
    UBOOL bFarMap = 0;
    UBOOL bHasDrive = appStrlen(URL) > 2 && URL[1] == ':';
    if (bHasDrive) {
        // A file name with a drive.
        Protocol = DefaultProtocol;
        Host = DefaultHost;
        Map = URL;
        Portal = DefaultPortal;
        URL = 0;
        bFarHost = 1;
        bFarMap = 1;
        Host = L"";
    } else {
        // A protocol.
        if (FindChar(URL, ':') && FindChar(URL, ':') > URL + 1
                && (!FindChar(URL, '.') || appStrchr(URL, ':') < appStrchr(URL, '.'))) {
            TCHAR *Start = URL;
            URL = FindChar(URL, ':');
            *URL++ = 0;
            Protocol = Start;
        }

        // Two slashes come before a host.
        if (*URL == '/') {
            URL++;
            if (*URL++ != '/') {
                *this = FURL();
                Valid = 0;
                return;
            }
            bFarHost = 1;
            Host = L"";
        }

        // A name with a dot is a host too, unless it is the file of a map or of a saved game.
        TCHAR *Dot = FindChar(URL, '.');
        if (Dot && Dot - URL > 0
                && (appStrnicmp(Dot + 1, *DefaultMapExt, DefaultMapExt.Len()) != 0
                    || appIsAlnum(Dot[DefaultMapExt.Len() + 1]))
                && (appStrnicmp(Dot + 1, *DefaultSaveExt, DefaultSaveExt.Len()) != 0
                    || appIsAlnum(Dot[DefaultSaveExt.Len() + 1]))) {
            TCHAR *Start = URL;
            URL = FindChar(URL, '/');
            if (URL)
                *URL++ = 0;
            TCHAR *PortText = FindChar(Start, ':');
            if (PortText) {
                *PortText++ = 0;
                Port = appAtoi(PortText);
            }
            Host = Start;
            if (appStricmp(*Protocol, *DefaultProtocol) == 0)
                Map = DefaultMap;
            else
                Map = L"";
            bFarHost = 1;
        }
    }

    // A new game keeps who the player is.
    if (Type == TRAVEL_Absolute && Base && IsInternal()) {
        for (INT i = 0; i < Base->Op.Num(); i++) {
            if (appStrnicmp(*Base->Op(i), L"Name=", 5) == 0
                    || appStrnicmp(*Base->Op(i), L"Team=", 5) == 0
                    || appStrnicmp(*Base->Op(i), L"Class=", 6) == 0
                    || appStrnicmp(*Base->Op(i), L"Skin=", 5) == 0
                    || appStrnicmp(*Base->Op(i), L"Face=", 5) == 0
                    || appStrnicmp(*Base->Op(i), L"Voice=", 6) == 0
                    || appStrnicmp(*Base->Op(i), L"OverrideClass=", 14) == 0) {
                TCHAR Key[100];
                const TCHAR *Value = appStrchr(*Base->Op(i), '=');
                if (Value)
                    appStrncpy(Key, *Base->Op(i), Value - *Base->Op(i) + 1);
                else
                    appStrcpy(Key, *Base->Op(i));
                if (appStrcmp(GetOption(Key, L""), L"") == 0)
                    new (Op) FString(Base->Op(i));
            }
        }
    }

    // What is left names the map, and perhaps a portal behind a slash.
    if (URL && *URL) {
        if (appStricmp(*Protocol, *DefaultProtocol) == 0) {
            bFarMap = 1;
            TCHAR *Slash = FindChar(URL, '/');
            if (Slash) {
                *Slash++ = 0;
                TCHAR *Next = FindChar(Slash, '/');
                if (Next) {
                    *Next++ = 0;
                    if (*Next) {
                        *this = FURL();
                        Valid = 0;
                        return;
                    }
                }
                Portal = Slash;
            }
        }
        Map = URL;
    }

    UBOOL bBad = appStrchr(*Protocol, ' ') || appStrchr(*Host, ' ') || appStrchr(*Portal, ' ')
            || (!bFarHost && !bFarMap && !Op.Num());
    if (bBad) {
        *this = FURL();
        Valid = 0;
    }
}
