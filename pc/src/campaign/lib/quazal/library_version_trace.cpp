// library_version_trace.cpp -- names the library in the log
#include "library_version.h"

#include "log.h"

namespace Quazal {

// LibraryVersion::GetCountry -- "RUS", written letter by letter so that the image does not show it. The name is
// invented.
const wchar_t *LibraryVersion::GetCountry()
{
    static wchar_t country[4];
    country[0] = L'R';
    country[1] = L'U';
    country[2] = L'S';
    country[3] = 0;
    return country;
}

// VIEW: functions of library_version.cpp that the compiler places here, to be joined with that file
inline const wchar_t *LibraryVersion::GetName() const { return m_name; }
inline const wchar_t *LibraryVersion::GetCopyright() { return L"Copyright (C) 1998-2004, Quazal Technologies Inc."; }
inline const wchar_t *LibraryVersion::GetFullText() const { return m_fullText; }

// TraceVersion -- logs the name of the library with a text. The name is invented.
void TraceVersion(const wchar_t *text)
{
    LibraryVersion version;
    Log::Printf(5, L"%s, %s", version.GetName(), version.GetFullText());
    Log::Printf(5, L"%s", LibraryVersion::GetCopyright());
    Log::Printf(5, text);
    Log::Printf(5, L"");
}

} // namespace Quazal
