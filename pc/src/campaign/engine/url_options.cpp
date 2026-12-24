// url_options.cpp -- FURL: its defaults, its options and what an address points to
#include "../core/app_text.h"
#include "../core/config_cache.h"
#include "url.h"

// FindChar: appStrchr for text that may be changed. The name is invented.
inline TCHAR *FindChar(TCHAR *Text, TCHAR Ch)
{
    return (TCHAR *)appStrchr(Text, Ch);
}

// FURL::IsInternal: whether the game itself opens the address.
UBOOL FURL::IsInternal() const
{
    return Protocol == DefaultProtocol;
}

// FURL::IsLocalInternal: whether the address is a map on this machine.
UBOOL FURL::IsLocalInternal() const
{
    return IsInternal() && Host.Len() == 0;
}

// FURL::SaveOption: writes the value of an option to the settings. The name is invented.
void FURL::SaveOption(const TCHAR *Section, const TCHAR *Key, const TCHAR *Filename) const
{
    for (INT i = 0; i < Op.Num(); i++) {
        TCHAR Text[1024];
        appStrcpy(Text, *Op(i));
        TCHAR *Value = FindChar(Text, '=');
        if (Value) {
            *Value++ = 0;
            if (appStricmp(Text, Key) == 0)
                GConfig->SetString(Section, Text, Value, Filename);
        }
    }
}

// FURL::GetOption: the text behind Match in the first option that starts with it.
const TCHAR *FURL::GetOption(const TCHAR *Match, const TCHAR *Default) const
{
    for (INT i = 0; i < Op.Num(); i++)
        if (appStrnicmp(*Op(i), Match, appStrlen(Match)) == 0)
            return *Op(i) + appStrlen(Match);
    return Default;
}

// FURL::operator==: two addresses are the same when all but their portals agree.
UBOOL FURL::operator==(const FURL &Other) const
{
    if (Protocol != Other.Protocol || Host != Other.Host || Map != Other.Map || Port != Other.Port
            || Op.Num() != Other.Op.Num())
        return 0;
    for (INT i = 0; i < Op.Num(); i++)
        if (Op(i) != Other.Op(i))
            return 0;
    return 1;
}

// FURL::StaticInit: reads the defaults from the settings.
void FURL::StaticInit()
{
    DefaultProtocol = GConfig->GetStr(L"URL", L"Protocol");
    DefaultProtocolDescription = GConfig->GetStr(L"URL", L"ProtocolDescription");
    DefaultName = GConfig->GetStr(L"URL", L"Name");
    DefaultMap = GConfig->GetStr(L"URL", L"Map");
    DefaultLocalMap = GConfig->GetStr(L"URL", L"LocalMap");
    DefaultHost = GConfig->GetStr(L"URL", L"Host");
    DefaultPortal = GConfig->GetStr(L"URL", L"Portal");
    DefaultMapExt = GConfig->GetStr(L"URL", L"MapExt");
    DefaultMapSuffix = L".";
    DefaultMapSuffix += DefaultMapExt;
    DefaultSaveExt = GConfig->GetStr(L"URL", L"SaveExt");
    DefaultPort = appAtoi(GConfig->GetStr(L"URL", L"Port"));
}

// FURL::LoadOptions: adds every line of a section of the settings as an option. The name is invented.
void FURL::LoadOptions(const TCHAR *Section, const TCHAR *Filename)
{
    TCHAR Text[32000];
    const TCHAR *Line = Text;
    GConfig->GetSection(Section, Text, ARRAY_COUNT(Text), Filename);
    while (*Line) {
        AddOption(Line);
        Line += appStrlen(Line) + 1;
    }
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
