// url_parse_link.cpp -- the functions FURL's reader calls, linked in as context
//
// Each body follows the recorded unit named above it. They give the reader the places where these
// functions take their arguments. Never a unit of its own.
#include "url_parse.h"
#include "url_copy.h"
#include "url_destroy.h"

// FURL::FURL (versus-vd-133490)
FURL::FURL(const TCHAR *LocalFilename)
    : Protocol(DefaultProtocol)
    , Host(DefaultHost)
    , Port(DefaultPort)
    , Map(LocalFilename ? FString(LocalFilename) : DefaultMap)
    , Op()
    , Portal(DefaultPortal)
    , Valid(1)
{
}

// FURL::IsInternal (versus-vd-1343a0)
UBOOL FURL::IsInternal() const
{
    return appStricmp(*Protocol, *DefaultProtocol) == 0;
}

// FURL::GetOption (versus-vd-1345b0)
const TCHAR *FURL::GetOption(const TCHAR *Match, const TCHAR *Default) const
{
    for (INT i = 0; i < Op.Num(); i++) {
        if (appStrnicmp(*Op(i), Match, appStrlen(Match)) == 0)
            return *Op(i) + appStrlen(Match);
    }
    return Default;
}

// FURL::AddOption (versus-url-add-option)
void FURL::AddOption(const TCHAR *Str)
{
    INT Match = wcschr(Str, '=') ? wcschr(Str, '=') + 1 - Str : appStrlen(Str) + 1;
    INT i;
    for (i = 0; i < Op.Num(); i++) {
        if (_wcsnicmp(*Op(i), Str, Match) == 0)
            break;
    }
    if (i == Op.Num())
        new (Op) FString(Str);
    else
        Op(i) = Str;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_URLParts(FURL *URL, const TCHAR *Text)
{
    Escape(&GMalloc);
    FURL Plain(Text);
    FURL Other(Text + 1);
    URL->AddOption(Text);
    Escape(&Plain);
    Escape(&Other);
}
