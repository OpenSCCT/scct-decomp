// url.h -- FURL, the address of a level: a map, the machine that plays it and the options
#ifndef VERSUS_ENGINE_URL_H
#define VERSUS_ENGINE_URL_H

#include "../core/containers.h"
#include "travel_type.h"

// 0x44 bytes. The defaults come from the section [URL] of the configuration.
class FURL {
public:
    FString Protocol;
    FString Host;
    INT Port;                   // 0x18
    FString Map;
    TArray<FString> Op;         // 0x28
    FString Portal;
    UBOOL Valid;                // 0x40

    static FString DefaultProtocol;
    static FString DefaultProtocolDescription;
    static FString DefaultName;
    static FString DefaultMap;
    static FString DefaultLocalMap;
    static FString DefaultHost;
    static FString DefaultPortal;
    static FString DefaultMapExt;
    static FString DefaultSaveExt;
    static INT DefaultPort;

    FURL(const TCHAR *LocalFilename = 0);
    FURL(FURL *Base, const TCHAR *TextURL, ETravelType Type);
    // The copy constructor (0xca9b0) and the destructor (0xa7d70) stand on their own in retail.
    FURL(const FURL &Other);
    ~FURL();

    static void StaticInit();
    static void StaticExit();

    UBOOL IsInternal() const;
    UBOOL IsLocalInternal() const;
    UBOOL HasOption(const TCHAR *Test) const;
    const TCHAR *GetOption(const TCHAR *Match, const TCHAR *Default) const;
    void AddOption(const TCHAR *Str);
    FString String(UBOOL FullyQualified = 0) const;

    friend FArchive &operator<<(FArchive &Ar, FURL &U);
};

#endif // VERSUS_ENGINE_URL_H
