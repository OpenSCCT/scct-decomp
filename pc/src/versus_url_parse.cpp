// versus_url_parse.cpp -- reading a URL from text
#include "versus_url_parse.h"

// The first '?' or '#' in Text, where a URL's options or its portal begin. Name invented.
inline TCHAR *FindSeparator(TCHAR *Text)
{
    TCHAR *Option = appStrchr(Text, '?');
    TCHAR *Portal = appStrchr(Text, '#');
    return Option && (!Portal || Option < Portal) ? Option : Portal;
}

// FURL::FURL, 0x133560: reads TextURL. A partial or relative one takes what it leaves out from
// Base.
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
    appStrncpy(Temp, TextURL, 1024);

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
                    && appStricmp(*Base->Op(i), L"LOAD") != 0
                    && appStricmp(*Base->Op(i), L"QUIET") != 0)
                new (Op) FString(Base->Op(i));
        }
    }

    while (*URL == ' ')
        URL++;

    // The options and the portal come off the end.
    TCHAR *s = FindSeparator(URL);
    if (s) {
        TCHAR OptionChar = *s;
        TCHAR NextChar = 0;
        *s++ = 0;
        do {
            TCHAR *t = FindSeparator(s);
            if (t) {
                NextChar = *t;
                *t++ = 0;
            }
            if (appStrchr(s, ' ')) {
                *this = FURL();
                Valid = 0;
                return;
            }
            if (OptionChar == '?')
                AddOption(s);
            else
                Portal = s;
            s = t;
            OptionChar = NextChar;
        } while (s);
    }

    UBOOL FarHost = 0;
    UBOOL FarMap = 0;
    if (appStrlen(URL) > 2 && URL[1] == ':') {
        // A file name with a drive.
        Protocol = DefaultProtocol;
        Host = DefaultHost;
        Map = URL;
        Portal = DefaultPortal;
        URL = 0;
        FarHost = 1;
        FarMap = 1;
        Host = L"";
    } else {
        // A protocol.
        if (appStrchr(URL, ':') && appStrchr(URL, ':') > URL + 1
                && (!appStrchr(URL, '.') || appStrchr(URL, ':') < appStrchr(URL, '.'))) {
            TCHAR *Start = URL;
            URL = appStrchr(URL, ':');
            *URL++ = 0;
            Protocol = Start;
        }

        // Two slashes come before a host.
        if (*URL == '/') {
            URL++;
            // FAKEMATCH: the original is the condition without its first test, which generates no
            // code. It only halves how often the link expects this block to run, and with that
            // makes the assignment a call.
            if (this && *URL++ != '/') {
                *this = FURL();
                Valid = 0;
                return;
            }
            FarHost = 1;
            Host = L"";
        }

        // A name with a dot is a host too, unless it is a map's or a saved game's file.
        // FAKEMATCH: the original is the condition without its second test of Dot, which generates
        // no code. It keeps the second appIsAlnum a call.
        TCHAR *Dot = appStrchr(URL, '.');
        if (Dot && Dot - URL > 0
                && (appStrnicmp(Dot + 1, *DefaultMapExt, DefaultMapExt.Len()) != 0
                    || appIsAlnum(Dot[DefaultMapExt.Len() + 1]))
                && Dot && (appStrnicmp(Dot + 1, *DefaultSaveExt, DefaultSaveExt.Len()) != 0
                    || appIsAlnum(Dot[DefaultSaveExt.Len() + 1]))) {
            TCHAR *Start = URL;
            URL = appStrchr(URL, '/');
            if (URL)
                *URL++ = 0;
            TCHAR *PortText = appStrchr(Start, ':');
            if (PortText) {
                *PortText++ = 0;
                Port = appAtoi(PortText);
            }
            Host = Start;
            if (appStricmp(*Protocol, *DefaultProtocol) == 0)
                Map = DefaultMap;
            else
                Map = L"";
            FarHost = 1;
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
                TCHAR *Value = appStrchr(*Base->Op(i), '=');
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
            FarMap = 1;
            TCHAR *Slash = appStrchr(URL, '/');
            if (Slash) {
                *Slash++ = 0;
                TCHAR *Next = appStrchr(Slash, '/');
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
            || (!FarHost && !FarMap && !Op.Num());
    if (bBad) {
        *this = FURL();
        Valid = 0;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_133560(FURL *Base, const TCHAR *Text)
{
    Escape(&GMalloc);
    Escape(&FURL::DefaultProtocol);
    Escape(&FURL::DefaultHost);
    Escape(&FURL::DefaultMap);
    Escape(&FURL::DefaultPortal);
    Escape(&FURL::DefaultMapExt);
    Escape(&FURL::DefaultSaveExt);
    Escape(&FURL::DefaultPort);
    FURL First(Base, Text, TRAVEL_Absolute);
    FURL Second(&First, Text, TRAVEL_Partial);
    Escape(&First);
    Escape(&Second);
}
