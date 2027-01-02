// output_device_file.h -- FOutputDeviceFile, the output device that writes the log file
//
// The names of the class and its members are those of Versus. The program itself names none of them.
#ifndef CAMPAIGN_CORE_OUTPUT_DEVICE_FILE_H
#define CAMPAIGN_CORE_OUTPUT_DEVICE_FILE_H

#include "archive.h"
#include "output_device.h"

class FOutputDeviceFile : public FOutputDevice {
public:
    FOutputDeviceFile();                                            // 0x17b0
    ~FOutputDeviceFile();                                           // 0x17d0
    virtual void Serialize(const TCHAR *Data, EName Event);         // 0x8480

    FArchive *LogAr;            // the open file
    TCHAR Filename[1024];
    UBOOL Opened;               // was open once: the next writer appends
    UBOOL Dead;                 // could not be opened
};

TCHAR *NextNameText();          // 0x16e0, name invented: the next buffer of the ring that names are widened into

#endif // CAMPAIGN_CORE_OUTPUT_DEVICE_FILE_H
