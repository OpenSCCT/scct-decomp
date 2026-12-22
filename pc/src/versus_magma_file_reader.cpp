// versus_magma_file_reader.cpp -- the menus' file reader over the engine's file manager
#include "versus_build.h"
#include "unreal_types.h"

class FOutputDevice;

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *Data, INT Count);
};

class FFileManager {
public:
    virtual void Init(UBOOL bStartup);
    virtual void unk_vf04();
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error,
        INT unk_10);
};

extern FFileManager *GFileManager;
extern FOutputDevice *GNull;

TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh = 0);

// Invented name: the reader whose vtable the destructor unit at 0x150910 installs.
class MagmaFileReader {
public:
    virtual ~MagmaFileReader();
    virtual bool Open(const char *Filename);
    virtual void Close();
    virtual void Read(void *Data, INT Count);

    FArchive *Archive;
};

// MagmaFileReader::Open
bool MagmaFileReader::Open(const char *Filename)
{
    Archive = GFileManager->CreateFileReader(appFromAnsi(Filename), 0, GNull, 0);
    return Archive ? true : false;
}

// MagmaFileReader::Read
void MagmaFileReader::Read(void *Data, INT Count)
{
    if (Archive && Count)
        Archive->Serialize(Data, Count);
}
