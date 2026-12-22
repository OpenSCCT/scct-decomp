// versus_output_device_file.cpp -- the output device that writes the log file
#include "versus_build.h"
#include "versus_file_manager.h"

struct SYSTEMTIME {
    _WORD wYear;
    _WORD wMonth;
    _WORD wDayOfWeek;
    _WORD wDay;
    _WORD wHour;
    _WORD wMinute;
    _WORD wSecond;
    _WORD wMilliseconds;
};
extern "C" {
__declspec(dllimport) void __stdcall GetLocalTime(SYSTEMTIME *SystemTime);
__declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *Dest, const TCHAR *Source);
}

inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Source) { return wcscpy(Dest, Source); }
inline TCHAR *appStrcat(TCHAR *Dest, const TCHAR *Source) { return wcscat(Dest, Source); }
inline const TCHAR *appCmdLine() { return GCmdLine; }
inline ANSICHAR ToAnsi(TCHAR c) { return (_WORD)c < 0x100 ? c : 0x7f; }

const TCHAR *appBaseDir();
const TCHAR *appPackage();
const TCHAR *appTimestamp();

#define ARRAY_COUNT(Array) (sizeof(Array) / sizeof((Array)[0]))

extern FFileManager *GFileManager;
extern UBOOL GIsCriticalError;
extern UBOOL GInCriticalLog;                // the function's own guard
extern FOutputDevice *GLogHook;             // a second device that gets every line

extern const TCHAR LineTerminator[];        // "\r\n"

// Event 0x245 goes to the window's title, not to the file.
static const EName NAME_Title = static_cast<EName>(0x245);
enum { FILEWRITE_Flags = 0x28, FILEWRITE_Append = 0x10 };

// The class is not named in the program.
class FOutputDeviceFile : public FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Data, EName Event);
    virtual void Flush();

    FArchive *LogAr;
    TCHAR Filename[1024];
    UBOOL Opened;
    UBOOL Dead;
};

inline const TCHAR *SafeString(EName Event)
{
    return FName::Initialized ? FName::Names(Event)->Name : L"Uninitialized";
}

// FOutputDeviceFile::Serialize: opens the log file on first use and writes one line to it.
void FOutputDeviceFile::Serialize(const TCHAR *Data, EName Event)
{
    if (!GIsCriticalError || GInCriticalLog) {
        if (!FName::SafeSuppressed(Event)) {
            if (!LogAr && !Dead) {
                if (!Filename[0]) {
                    appStrcpy(Filename, appBaseDir());
                    if (!Parse(appCmdLine(), L"LOG=", Filename + appStrlen(Filename),
                               ARRAY_COUNT(Filename) - appStrlen(Filename)) &&
                        !Parse(appCmdLine(), L"ABSLOG=", Filename, ARRAY_COUNT(Filename))) {
                        appStrcat(Filename, appPackage());
                        SYSTEMTIME Time;
                        GetLocalTime(&Time);
                        TCHAR Stamp[32];
                        appSprintf(Stamp, L"_%02d%02d-%02dh%02d-%02ds", Time.wMonth, Time.wDay,
                                   Time.wHour, Time.wMinute, Time.wSecond);
                        appStrcat(Filename, Stamp);
                        appStrcat(Filename, L".log");
                    }
                }
                LogAr = GFileManager->CreateFileWriter(
                    Filename, FILEWRITE_Flags | (Opened ? FILEWRITE_Append : 0), GNull, 0);
                if (LogAr) {
                    Opened = 1;
                    Logf(NAME_Log, L"Log file open, %s", appTimestamp());
                } else {
                    Dead = 1;
                }
            }
            if (LogAr && Event != NAME_Title) {
                TCHAR Raw[1024];
                ANSICHAR Ansi[1024];
                appSprintf(Raw, L"%s: %s%s", SafeString(Event), Data, LineTerminator);
                INT i;
                for (i = 0; Raw[i]; i++)
                    Ansi[i] = ToAnsi(Raw[i]);
                Ansi[i] = 0;
                LogAr->Serialize(Ansi, i);
            }
            if (GLogHook)
                GLogHook->Serialize(Data, Event);
        }
    } else {
        GInCriticalLog = 1;
        try {
            Serialize(Data, Event);
        } catch (...) {
        }
        GInCriticalLog = 0;
    }
}
