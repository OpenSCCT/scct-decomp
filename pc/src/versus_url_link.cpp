// versus_url_link.cpp -- a URL's constructor and destructor, linked in as context
//
// The destructor is the function of the unit versus-vd-a7d70, which names no class. The
// constructor is a FAKEMATCH: it only stands for retail's at RVA 0x133560: both take every argument on the stack.
// Never a unit of its own.
#include "versus_core_objects.h"

enum ETravelType { TRAVEL_Absolute, TRAVEL_Partial, TRAVEL_Relative };

class FURL {
public:
    FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type);
    ~FURL();

    FString Protocol;
    FString Host;
    INT Port;
    FString Map;
    TArray<FString> Op;
    FString Portal;
    INT Valid;
};

__declspec(noinline) FURL::FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type)
    : Protocol(L"unreal"), Host(L""), Port(Type), Map(TextURL), Portal(L""), Valid(1)
{
    try {
        if (Base) {
            Protocol = Base->Protocol;
            Host = Base->Host;
        }
    } catch (...) {
        Valid = 0;
    }
}

__declspec(noinline) FURL::~FURL()
{
}

// Scaffolding for the link, not part of the unit.
void Driver_URL(const TCHAR *Text, INT *Values)
{
    FURL A(0, Text, TRAVEL_Absolute);
    FURL B(&A, Text + 1, TRAVEL_Partial);
    Values[0] = A.Valid;
    Values[1] = B.Valid;
}
