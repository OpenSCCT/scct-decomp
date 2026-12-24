// library_version.cpp -- which build of Quazal Net-Z this is
#include "library_version.h"

#include "log.h"

#include <stdio.h>

namespace Quazal {

// LibraryVersion::LibraryVersion -- the version of this library.
LibraryVersion::LibraryVersion()
{
    wcscpy(m_name, L"Quazal Net-Z");
    Set(4, 1, L"SP2");
}

// LibraryVersion::Set -- writes the texts. The name is invented.
void LibraryVersion::Set(unsigned short major, unsigned short minor, const wchar_t *servicePack)
{
    m_major = major;
    m_minor = minor;
    m_version = (major << 16) | minor;
    m_build = 1224;
    m_revision = 18;
    m_fullBuild = (1224 << 16) | 18;
    if (servicePack != 0) {
        swprintf(m_versionText, L"Version %d.%d [%s]", major, minor, servicePack);
    } else {
        swprintf(m_versionText, L"Version %d.%d", major, minor);
    }
    swprintf(m_buildText, L"%s (Build %d.%d)", m_versionText, m_build, m_revision);
    swprintf(m_fullText, L"%s (Build %d.%d, %s, %s)", m_versionText, m_build, m_revision, L"Unicode", L"Release");
}

// LibraryVersion::GetName -- the name of the library. The name of the function is invented.
const wchar_t *LibraryVersion::GetName() const
{
    return m_name;
}

// LibraryVersion::GetCopyright -- who made the library. The name is invented.
const wchar_t *LibraryVersion::GetCopyright()
{
    return L"Copyright (C) 1998-2004, Quazal Technologies Inc.";
}

// LibraryVersion::GetVersionText -- the version as text. The name is invented.
const wchar_t *LibraryVersion::GetVersionText() const
{
    return m_versionText;
}

// LibraryVersion::GetBuildText -- the version and the build as text. The name is invented.
const wchar_t *LibraryVersion::GetBuildText() const
{
    return m_buildText;
}

// LibraryVersion::GetFullText -- the version, the build and its kind as text. The name is invented.
const wchar_t *LibraryVersion::GetFullText() const
{
    return m_fullText;
}

// LibraryVersion::GetVersion -- both parts of the version. The name is invented.
unsigned int LibraryVersion::GetVersion() const
{
    return m_version;
}

// LibraryVersion::GetBuild -- both parts of the build. The name is invented.
unsigned int LibraryVersion::GetBuild() const
{
    return m_fullBuild;
}

// LibraryVersion::Trace -- logs the name of the library with a text. The name is invented.
void LibraryVersion::Trace(const wchar_t *text) const
{
    Log::Printf(5, L"%s, %s", GetName(), GetFullText());
    Log::Printf(5, L"%s", GetCopyright());
    Log::Printf(5, text);
    Log::Printf(5, L"");
}

// TraceVersion -- logs the name of the library with a text. The name is invented.
void TraceVersion(const wchar_t *text)
{
    LibraryVersion version;
    version.Trace(text);
}

} // namespace Quazal
