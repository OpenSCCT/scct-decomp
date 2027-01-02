// output_device_file.cpp -- the output device that writes the log file
#include "output_device_file.h"
#include "app_time.h"

// NextNameText: the next buffer of the ring that names are widened into. The name is invented.
TCHAR *NextNameText()
{
    TCHAR *Buffer = GNameTexts[GNameTextIndex];
    GNameTextIndex = (GNameTextIndex + 1) % 1024;
    return Buffer;
}

// FOutputDeviceFile::FOutputDeviceFile: the file is opened with the first line. The class name is that of Versus.
FOutputDeviceFile::FOutputDeviceFile()
    : LogAr(0), Opened(0), Dead(0)
{
    Filename[0] = 0;
}

// FOutputDeviceFile::~FOutputDeviceFile: writes the last line and closes the file. The class name is that of Versus.
FOutputDeviceFile::~FOutputDeviceFile()
{
    if (LogAr) {
        Logf(NAME_Log, L"Log file closed, %s", appTimestamp());
        delete LogAr;
        LogAr = 0;
    }
}
