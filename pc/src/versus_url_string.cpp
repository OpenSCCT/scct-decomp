// versus_url_string.cpp -- FURL::String, 0x134050: writes a URL out as text
#include "versus_url_layout.h"

// FURL::String, 0x134050
FString FURL::String(UBOOL bFullyQualified) const
{
    FString Result;

    if (Protocol != DefaultProtocol || bFullyQualified) {
        Result += *Protocol;
        Result += L":";
        if (Host != DefaultHost)
            Result += L"//";
    }
    if (Host != DefaultHost || Port != DefaultPort) {
        Result += *Host;
        if (Port != DefaultPort) {
            Result += L":";
            Result += *FString::Printf(L"%i", Port);
        }
        Result += L"/";
    }
    if (Map.Num())
        Result += *Map;
    for (INT i = 0; i < Op.Num(); i++) {
        Result += L"?";
        Result += *Op(i);
    }
    if (Portal.Num()) {
        Result += L"#";
        Result += *Portal;
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_134050(const FURL *A, const FURL *B, UBOOL bFullyQualified)
{
    Escape(&FURL::DefaultProtocol);
    Escape(&FURL::DefaultHost);
    Escape(&FURL::DefaultPort);
    Escape(&A->String(bFullyQualified));
    Escape(&B->String(0));
}
