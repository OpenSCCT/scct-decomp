// versus_output_device_file_cleanup.cpp -- the global log file device and its destruction at exit
#include "versus_build.h"
#include "versus_output_device.h"

const TCHAR *appTimestamp();

// Event 0x24c marks the line that says the log file was closed. The name is invented.
static const EName NAME_LogClosed = static_cast<EName>(0x24c);

class FArchive {
public:
    virtual ~FArchive();
};

// The class is not named in the program. Its other methods are in versus_output_device_file.cpp.
class FOutputDeviceFile : public FOutputDevice {
public:
    FOutputDeviceFile() : LogAr(0), Opened(0), Dead(0) { Filename[0] = 0; }
    ~FOutputDeviceFile()
    {
        if (LogAr) {
            Logf(NAME_LogClosed, L"Log file closed, %s", appTimestamp());
            delete LogAr;
            LogAr = 0;
        }
    }
    virtual void Serialize(const TCHAR *Data, EName Event);
    virtual void Flush();

    FArchive *LogAr;
    TCHAR Filename[1024];
    UBOOL Opened;
    UBOOL Dead;
};

// The compiler generates the function that destroys the device at exit. The name is invented.
FOutputDeviceFile GLogFile;
