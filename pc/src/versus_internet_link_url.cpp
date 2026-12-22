// versus_internet_link_url.cpp -- AInternetLink::execParseURL
#include "versus_ipdrv_links.h"

enum ETravelType { TRAVEL_Absolute, TRAVEL_Partial, TRAVEL_Relative };

class FURL {
public:
    FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type);
    ~FURL();

    FString Protocol;
    FString Host;
    INT     Port;
    FString Map;
    BYTE    unk_28[0xc];
    FString Portal;
    INT     Valid;
};

#define P_GET_STR_REF(Var) FString Var##T; P_GET_REF(FString, Var)

// AInternetLink::execParseURL
void AInternetLink::execParseURL(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(URL);
    P_GET_STR_REF(Addr);
    P_GET_INT_REF(PortNum);
    P_GET_STR_REF(LevelName);
    P_GET_STR_REF(EntryName);
    P_FINISH;

    FURL TheURL(0, *URL, TRAVEL_Absolute);
    *Addr = TheURL.Host;
    *PortNum = TheURL.Port;
    *LevelName = TheURL.Map;
    *EntryName = TheURL.Portal;
    *(UBOOL *)Result = 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_parse_url(Native *Out)
{
    Escape(GNatives);
    *Out++ = (Native)&AInternetLink::execParseURL;
}
