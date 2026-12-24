// library_version.h -- which build of Quazal Net-Z this is
#ifndef CAMPAIGN_QUAZAL_LIBRARY_VERSION_H
#define CAMPAIGN_QUAZAL_LIBRARY_VERSION_H

#include <wchar.h>

namespace Quazal {

// The name, the numbers and the texts of a library. The names are invented.
class LibraryVersion {
public:
    LibraryVersion();                                                                   // 0x4b75e0
    virtual ~LibraryVersion();                                                          // slot 0

    const wchar_t *GetName() const;                                                     // 0x4b7750
    static const wchar_t *GetCopyright();                                               // 0x4b7760
    const wchar_t *GetVersionText() const;                                              // 0x4b7770
    const wchar_t *GetBuildText() const;                                                // 0x4b7780
    static const wchar_t *GetCountry();                                                 // 0x4b7790
    const wchar_t *GetFullText() const;                                                 // 0x4b77c0
    unsigned int GetVersion() const;                                                    // 0x4b77d0
    unsigned int GetBuild() const;                                                      // 0x4b77e0
    void Trace(const wchar_t *text) const;                                              // 0x4b7810

private:
    void Set(unsigned short major, unsigned short minor, const wchar_t *servicePack);   // 0x4b7690

    unsigned short m_major;         // +0x04
    unsigned short m_minor;         // +0x06
    unsigned short m_build;         // +0x08
    unsigned short m_revision;      // +0x0a
    unsigned int m_version;         // +0x0c: both parts of the version
    unsigned int m_fullBuild;       // +0x10: both parts of the build
    bool unk_14;                    // +0x14
    wchar_t m_name[0x80];           // +0x16
    wchar_t m_versionText[0x80];    // +0x116
    wchar_t m_buildText[0x100];     // +0x216
    wchar_t m_fullText[0x100];      // +0x416
};

// TraceVersion -- logs the name of the library with a text. The name is invented.
void TraceVersion(const wchar_t *text);                                                 // 0x4b7870

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_LIBRARY_VERSION_H
