// url_is_local_internal.cpp -- FURL::IsInternal, FURL::IsLocalInternal
//
// FURL::String, FURL::IsInternal, FURL::IsLocalInternal.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/containers.h"
#include "../core/string_compare.h"
#include "url.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);

inline INT appStricmp(const TCHAR *S1, const TCHAR *S2) { return _wcsicmp(S1, S2); }

// FURL::IsInternal
UBOOL FURL::IsInternal() const
{
    return appStricmp(*Protocol, *DefaultProtocol) == 0;
}

// FURL::IsLocalInternal
UBOOL FURL::IsLocalInternal() const
{
    return IsInternal() && Host.Len() == 0;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void SinkBool(UBOOL);

#pragma inline_depth(0)
void Driver_1343a0(const FURL *U1, const FURL *U2)
{
    Escape(&FURL::DefaultProtocol);
    SinkBool(U1->IsInternal());
    SinkBool(U2->IsInternal());
}

void Driver_1343f0(const FURL *U1)
{
    Escape(&FURL::DefaultProtocol);
    SinkBool(0);
    SinkBool(U1->IsLocalInternal());
    SinkBool(U1->IsLocalInternal());
}
#pragma inline_depth()
