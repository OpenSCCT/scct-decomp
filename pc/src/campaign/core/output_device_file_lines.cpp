// output_device_file_lines.cpp -- opens the log file on the first line and writes the lines to it
#include "output_device_file.h"
#include "app_text.h"
#include "app_time.h"
#include "file_manager.h"
#include "program_state.h"

const TCHAR *appBaseDir();                      // 0x3d1f90
const TCHAR *appPackage();                      // 0x3d2220

extern FOutputDevice *GLogHook;                 // 0x11230564
extern UBOOL GInCriticalLog;                    // 0x111f3334, name of Versus: Serialize is calling itself

// The flags of the writer. The names are invented.
#define FILEWRITE_Log 0x28
#define FILEWRITE_Append 0x10

inline ANSICHAR ToAnsi(TCHAR Ch) { return (_WORD)Ch < 0x100 ? Ch : 0x7f; }

// FOutputDeviceFile::Serialize: opens the log file on first use and writes one line to it. The name of the file comes
// from the command line or from the package and the number of the instance.
void FOutputDeviceFile::Serialize(const TCHAR *Data, EName Event)
{
    if (GIsCriticalError && !GInCriticalLog) {
        GInCriticalLog = 1;
        try {
            Serialize(Data, Event);
        } catch (...) {
        }
        GInCriticalLog = 0;
        return;
    }
    if (FName::SafeSuppressed(Event))
        return;
    if (!LogAr && !Dead) {
        if (!Filename[0]) {
            appStrcpy(Filename, appBaseDir());
            if (!Parse(appCmdLine(), L"LOG=", Filename + appStrlen(Filename),
                       ARRAY_COUNT(Filename) - appStrlen(Filename))
                && !Parse(appCmdLine(), L"ABSLOG=", Filename, ARRAY_COUNT(Filename))) {
                TCHAR Name[255] = L"\0";
                INT Instance = 0;
                Parse(appCmdLine(), L"-i=", Instance);
                appSprintf(Name, L"%s_%d.log", appPackage(), Instance);
                appStrcat(Filename, Name);
            }
        }
        LogAr = GFileManager->CreateFileWriter(Filename, FILEWRITE_Log | (Opened ? FILEWRITE_Append : 0), GNull);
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
        appSprintf(Raw, L"%s: %s%s",
                   FName::Initialized ? CopyAnsiToUnicode(NextNameText(), FName::Names(Event)->Name) : L"Uninitialized",
                   Data, L"\r\n");
        INT i;
        for (i = 0; Raw[i]; i++)
            Ansi[i] = ToAnsi(Raw[i]);
        Ansi[i] = 0;
        LogAr->Serialize(Ansi, i);
        LogAr->Flush();
    }
    if (GLogHook)
        GLogHook->Serialize(Data, Event);
}
