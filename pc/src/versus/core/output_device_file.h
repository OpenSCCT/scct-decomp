// output_device_file.h -- the output device that writes the log file (Versus)
#ifndef VERSUS_CORE_OUTPUT_DEVICE_FILE_H
#define VERSUS_CORE_OUTPUT_DEVICE_FILE_H

#include "output_device.h"
#include "archive.h"

const TCHAR *appTimestamp();

// The class and its members are not named in the program.
class FOutputDeviceFile : public FOutputDevice {
public:
    FOutputDeviceFile() : LogAr(0), Opened(0), Dead(0) { Filename[0] = 0; }
    ~FOutputDeviceFile()
    {
        if (LogAr) {
            Logf(NAME_Log, L"Log file closed, %s", appTimestamp());
            delete LogAr;
            LogAr = 0;
        }
    }
    virtual void Serialize(const TCHAR *Data, EName Event);
    virtual void Flush();

    FArchive *LogAr;            // the open file
    TCHAR     Filename[1024];
    UBOOL     Opened;           // was open once, so the next writer appends
    UBOOL     Dead;             // could not be opened
};

extern UBOOL GInCriticalLog;        // set while a critical error is written to the log; name invented

#endif
