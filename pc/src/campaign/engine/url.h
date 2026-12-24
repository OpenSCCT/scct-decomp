// url.h -- FURL, the address of a map
//
// The members and their offsets are the script structure Engine.GameEngine.URL. The names of the methods and of the
// defaults are those of Versus, where the guard texts of the shipped editor and the keys that StaticInit reads give
// them.
#ifndef CAMPAIGN_ENGINE_URL_H
#define CAMPAIGN_ENGINE_URL_H

#include "../core/containers.h"

enum ETravelType {
    TRAVEL_Absolute,
    TRAVEL_Partial,
    TRAVEL_Relative
};

// 0x44 bytes. The defaults come from the section [URL] of the settings.
struct FURL {
    FString         Protocol;   // 0x0
    FString         Host;       // 0xc
    INT             Port;       // 0x18
    FString         Map;        // 0x1c
    TArray<FString> Op;         // 0x28, the options
    FString         Portal;     // 0x34
    UBOOL           Valid;      // 0x40

    static INT      DefaultPort;                    // 0x1120a9e0
    static FString  DefaultProtocol;                // 0x1120a9e4
    static FString  DefaultProtocolDescription;     // 0x1120a9f0
    static FString  DefaultName;                    // 0x1120a9fc
    static FString  DefaultMap;                     // 0x1120aa08
    static FString  DefaultLocalMap;                // 0x1120aa14
    static FString  DefaultHost;                    // 0x1120aa20
    static FString  DefaultPortal;                  // 0x1120aa2c
    static FString  DefaultMapExt;                  // 0x1120aa38
    static FString  DefaultMapSuffix;               // 0x1120aa44: a dot and DefaultMapExt, name invented
    static FString  DefaultSaveExt;                 // 0x1120aa50

    FURL(const TCHAR *Filename = 0);                                        // 0x1d2120
    FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type);               // 0x1d21c0

    static void  StaticInit();                                              // 0x1d1ae0
    static void  StaticExit();                                              // 0x1d1730

    UBOOL        IsInternal() const;                                        // 0x1d17c0
    UBOOL        IsLocalInternal() const;                                   // 0x1d1810
    UBOOL        HasOption(const TCHAR *Test) const;                        // 0x1d1930
    const TCHAR *GetOption(const TCHAR *Match, const TCHAR *Default) const; // 0x1d1990
    void         AddOption(const TCHAR *Str);                               // 0x1d1f00
    FString      String(UBOOL FullyQualified = 0) const;                    // 0x1d1c70
    UBOOL        operator==(const FURL &Other) const;                       // 0x1d1a30

    // The names of these two are invented.
    void         LoadOptions(const TCHAR *Section, const TCHAR *Filename = 0);                      // 0x1d2000
    void         SaveOption(const TCHAR *Section, const TCHAR *Key, const TCHAR *Filename = 0) const; // 0x1d1860
};

FArchive &operator<<(FArchive &Ar, FURL &URL);      // 0x1d20b0

#endif // CAMPAIGN_ENGINE_URL_H
