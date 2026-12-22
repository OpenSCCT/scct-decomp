// versus_output_device_file_flush.cpp -- flushing the log file
#include "versus_build.h"
#include "unreal_types.h"

class FName;
class UObject;
#include "versus_archive_slots.h"

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event) = 0;
    virtual void Flush();
};

// The class is not named in the program; see versus_output_device_file.cpp.
class FOutputDeviceFile : public FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event);
    virtual void Flush();

    FArchive *LogAr;
};

// FOutputDeviceFile::Flush
void FOutputDeviceFile::Flush()
{
    if (LogAr)
        LogAr->Flush();
}
