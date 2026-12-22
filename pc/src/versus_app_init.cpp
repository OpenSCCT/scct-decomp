// versus_app_init.cpp -- the engine core's start-up
#include "versus_core_misc.h"

// The parts of the core this start-up brings up in turn.
class FFileManager {
public:
    virtual void Init(UBOOL bStartup) = 0;
    virtual void Virtual1() = 0;
    virtual void Virtual2() = 0;
    virtual void Virtual3() = 0;
    virtual INT FileSize(const TCHAR *Filename) = 0;
    virtual void Virtual5() = 0;
    virtual void Virtual6() = 0;
    virtual void Virtual7() = 0;
    virtual void Virtual8() = 0;
    virtual void Virtual9() = 0;
    virtual void Virtual10() = 0;
    virtual void Virtual11() = 0;
    virtual void Virtual12() = 0;
    virtual UBOOL SetDefaultDirectory(const TCHAR *Directory) = 0;
};

class FConfigCacheIni : public FConfigCache {
public:
    virtual void Virtual4() = 0;
    virtual void Virtual5() = 0;
    virtual void Virtual6() = 0;
    virtual void Virtual7() = 0;
    virtual void Virtual8() = 0;
    virtual void Virtual9() = 0;
    virtual void Virtual10() = 0;
    virtual void Virtual11() = 0;
    virtual void Virtual12() = 0;
    virtual void Virtual13() = 0;
    virtual void Init(const TCHAR *System, const TCHAR *User, UBOOL bRequire) = 0;
};
FConfigCacheIni *CreateConfigCache();

struct FMemStack {
    void Init(INT InDefaultChunkSize)
    {
        DefaultChunkSize = InDefaultChunkSize;
        TopChunk = 0;
        End = 0;
        Top = 0;
    }

    BYTE *Top;
    BYTE *End;
    INT DefaultChunkSize;
    void *TopChunk;
};

class FSharedTable {
public:
    static FSharedTable *Create(INT Count);
};

// FName::StaticInit. The shared header declares FName without it.
class FNameInit {
public:
    static void StaticInit();
};

class UObject {
public:
    static void StaticInit();
};
void SetLanguage(const TCHAR *Language);

extern FFileManager *GFileManager;
extern FConfigCacheIni *GConfigCache;
extern FOutputDevice *GLog;
extern FOutputDevice *GError;
extern FOutputDevice *GWarn;
extern DWORD GCRCTable[256];
extern BYTE GCeilLogTable[257];
extern TCHAR GErrorHist[];
extern TCHAR GIni[1024];
extern TCHAR GUserIni[];
extern UBOOL GIsStrict;
extern FMemStack GMem;
extern FSharedTable *GSharedTable;

const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);
const TCHAR *appBaseDir();
void appGetWindowsVersion();
void appPlatformInit();

inline UBOOL FindParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream)
        while ((Start = appStrfind(Start + 1, Param)) != 0)
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
    return 0;
}

// appInit: Package is not read here.
void appInit(const TCHAR *Package, const TCHAR *CmdLine, FMalloc *Malloc,
    FOutputDevice *Log, FOutputDevice *Error, FOutputDevice *Warn, FFileManager *FileManager)
{
    GFileManager = FileManager;

    for (DWORD iCRC = 0; iCRC < 256; iCRC++) {
        DWORD Value = iCRC << 24;
        for (INT j = 8; j; j--) {
            Value = Value & 0x80000000 ? (Value << 1) ^ 0x04c11db7 : Value << 1;
            GCRCTable[iCRC] = Value;
        }
    }

    for (INT i = 0, Power = -1, Count = 0; i <= 256; i++) {
        GCeilLogTable[i] = Power + 1;
        if (!i || ++Count >= 1 << Power) {
            Count = 0;
            Power++;
        }
    }

    // Skip the program's own name.
    if (*CmdLine == '\"') {
        CmdLine++;
        while (*CmdLine && *CmdLine != '\"')
            CmdLine++;
        if (*CmdLine)
            CmdLine++;
    }
    while (*CmdLine && *CmdLine != ' ')
        CmdLine++;
    if (*CmdLine)
        CmdLine++;
    wcscpy(GCmdLine, CmdLine);
    wcscpy(GErrorHist, L"General protection fault!\r\n\r\nHistory: ");

    GLog = Log;
    GWarn = Warn;
    GError = Error;
    if (Malloc != GMalloc)
        GMalloc = Malloc;
    FNameInit::StaticInit();
    GFileManager->Init(1);
    GFileManager->SetDefaultDirectory(appBaseDir());
    appGetWindowsVersion();
    GIsStrict = FindParam(GCmdLine, L"STRICT");
    if (!Parse(GCmdLine, L"INI=", GIni, 1024))
        wcscpy(GIni, L"Default.ini");
    GFileManager->FileSize(GIni);
    GConfigCache = CreateConfigCache();
    GConfigCache->Init(GIni, GUserIni, 1);
    const TCHAR *Language = GConfigCache->GetStr(L"Engine.Engine", 0, L"Language", 0);
    if (Language)
        SetLanguage(Language);
    UObject::StaticInit();
    GMem.Init(65536);
    GSharedTable = FSharedTable::Create(16);
    appPlatformInit();
}

// Scaffolding for the link, not part of the unit. A driver that calls several functions with double
// locals keeps its own stack aligned to eight bytes. The link then pads appInit's frame, which calls
// one such function too, exactly as it does in retail.
void DoubleUser1();
void DoubleUser2();
void DoubleUser3();
void Driver_Init(const TCHAR *CmdLine, FMalloc *Malloc, FOutputDevice *Log,
    FOutputDevice *Error, FOutputDevice *Warn, FFileManager *FileManager)
{
    appInit(CmdLine, CmdLine, Malloc, Log, Error, Warn, FileManager);
    DoubleUser1();
    DoubleUser2();
    DoubleUser3();
    appInit(CmdLine, CmdLine + 1, Malloc, Log, Error, Warn, FileManager);
}
