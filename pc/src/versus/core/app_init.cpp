// app_init.cpp -- the engine core's start-up
#include "misc.h"
#include "mem_stack.h"
#include "core_globals.h"
#include "../math/fast_math_tables.h"
#include "../classes/object_globals.h"
#include "shared_table.h"
#include "file_manager.h"
#include "../object/object.h"
#include "feedback_context.h"

FConfigCache *CreateConfigCache();

// FName::StaticInit. The shared header declares FName without it.
class FNameInit {
public:
    static void StaticInit();
};

void SetLanguage(const TCHAR *Language);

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
    GWarn = (FFeedbackContext *)Warn;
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
    GConfig = CreateConfigCache();
    GConfig->Init(GIni, GUserIni, 1);
    const TCHAR *Language = GConfig->GetStr(L"Engine.Engine", 0, L"Language", 0);
    if (Language)
        SetLanguage(Language);
    UObject::StaticInit();
    GMem.Init(65536);
    GSharedTable = FSharedTable::Create(16);
    appPlatformInit();
}

// Scaffolding for the link, not part of the units.
// A driver that calls several functions with double locals keeps its own stack aligned to eight
// bytes. The link then pads appInit's frame, which calls one such function too, exactly as it does
// in retail.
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
