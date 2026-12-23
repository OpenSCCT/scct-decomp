// sound_package.cpp -- the files that hold the streamed sounds of each package
#include "sound_package_files.h"
#include "../core/array_destroy.h"

extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION *Section);
}

unsigned int __cdecl ReadVorbisSource(void *Ptr, unsigned int Size, unsigned int Count,
    void *Source);
extern ov_callbacks VorbisCallbacks;

FSoundPackageFiles GSoundPackageFiles;

// FSoundPackageFiles::~FSoundPackageFiles
FSoundPackageFiles::~FSoundPackageFiles()
{
    Close();
    DeleteCriticalSection(&Section);
}

// FSoundPackageFiles::FSoundPackageFiles
FSoundPackageFiles::FSoundPackageFiles()
{
    Path = L"";
    SoundFile = HeaderFile = INVALID_HANDLE_VALUE;
    Folders.Empty(0);
    InitializeCriticalSection(&Section);
}

// FSoundPackageFiles::ReadPackages: forgets the packages known so far and reads them again.
UBOOL FSoundPackageFiles::ReadPackages()
{
    Sounds.Empty();
    Packages.Empty();
    INT i;
    for (i = 0; i < NUM_READERS; i++)
        Readers[i].bFree = 1;
    OpenFile(&HeaderFile, 1);
    return OpenFile(&SoundFile, 0);
}

// FSoundPackageFiles::OpenFile: opens the file of one kind in the first folder that has it and
// reads its list of packages.
UBOOL FSoundPackageFiles::OpenFile(HANDLE *File, UBOOL bHeader)
{
    if (*File != INVALID_HANDLE_VALUE)
        CloseHandle(*File);
    *File = INVALID_HANDLE_VALUE;
    INT i = 0;
    while (*File == INVALID_HANDLE_VALUE && i < Folders.Num()) {
        FString Filename(Folders(i));
        if (Path.Num())
            Append(Filename, &Path(0));
        if (bHeader)
            Append(Filename, L".hds");
        else
            Append(Filename, L".uas");
        *File = TCHAR_CALL_OS(CreateFileW(*Filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
            FILE_ATTRIBUTE_NORMAL, 0), CreateFileA(TCHAR_TO_ANSI(*Filename), GENERIC_READ,
            FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0));
        i++;
    }
    if (*File == INVALID_HANDLE_VALUE) {
        if (_wcsicmp(*Path, L"") != 0) {
            FString Missing(Path);
            if (bHeader)
                Missing += L".hds";
            else
                Missing += L".uas";
        }
        return 1;
    }
    SetFilePointer(*File, 0, 0, FILE_BEGIN);
    INT PackageCount;
    DWORD BytesRead;
    if (!ReadFile(*File, &PackageCount, sizeof(PackageCount), &BytesRead, 0)
        || BytesRead != sizeof(PackageCount))
        return 1;
    for (INT j = 0; j < PackageCount; j++) {
        ANSICHAR Name[0x40];
        DWORD Offset = 0;
        if (!ReadFile(*File, Name, sizeof(Name), &BytesRead, 0) || BytesRead != sizeof(Name))
            break;
        if (!ReadFile(*File, &Offset, sizeof(Offset), &BytesRead, 0)
            || BytesRead != sizeof(Offset))
            break;
        INT Index = Packages.Add();
        strcpy(Packages(Index).Name, Name);
        Packages(Index).Offset = Offset;
        Packages(Index).bLoaded = 0;
        Packages(Index).bHeaderFile = bHeader;
    }
    return 1;
}

// FSoundPackageFiles::SetPath: closes the files and reads those at the new path.
UBOOL FSoundPackageFiles::SetPath(FString InPath)
{
    Path = InPath;
    Close();
    return ReadPackages();
}

// FSoundPackageFiles::AddFolder: adds a folder where the files are looked for.
void FSoundPackageFiles::AddFolder(FString Folder)
{
    new(&Folders) FString(Folder);
}

// FSoundPackageFiles::LoadPackage: reads the table of the package with this name, once.
UBOOL FSoundPackageFiles::LoadPackage(const FString &Name)
{
    for (INT i = 0; i < Packages.Num(); i++) {
        if (Packages(i).bLoaded || strcmp(Packages(i).Name, TCHAR_TO_ANSI(*Name)) != 0)
            continue;
        EnterCriticalSection(&Section);
        HANDLE *File = Packages(i).bHeaderFile ? &HeaderFile : &SoundFile;
        if (*File == INVALID_HANDLE_VALUE)
            continue;
        SetFilePointer(*File, Packages(i).Offset, 0, FILE_BEGIN);
        INT SoundCount;
        DWORD BytesRead;
        if (!ReadFile(*File, &SoundCount, sizeof(SoundCount), &BytesRead, 0)
            || BytesRead != sizeof(SoundCount))
            continue;
        for (INT j = 0; j < SoundCount; j++) {
            ANSICHAR SoundName[0x40];
            if (!ReadFile(*File, SoundName, sizeof(SoundName), &BytesRead, 0)
                || BytesRead != sizeof(SoundName))
                break;
            INT Known;
            for (Known = 0; Known < Sounds.Num(); Known++) {
                if (strcmp(SoundName, TCHAR_TO_ANSI(Sounds(Known).Sound->GetName())) == 0)
                    break;
            }
            INT Index;
            if (Known == Sounds.Num())
                Index = Sounds.Add();
            else
                Index = Known;
            Sounds(Index).Sound = (USound *)UObject::StaticFindObject(USound::StaticClass(),
                ANY_PACKAGE, ANSI_TO_TCHAR(SoundName), 0);
            UBOOL bRead = ReadFile(*File, &Sounds(Index).Start, sizeof(DWORD), &BytesRead, 0)
                && BytesRead == sizeof(DWORD)
                && ReadFile(*File, &Sounds(Index).DataStart, sizeof(DWORD), &BytesRead, 0)
                && BytesRead == sizeof(DWORD)
                && ReadFile(*File, &Sounds(Index).DataEnd, sizeof(DWORD), &BytesRead, 0)
                && BytesRead == sizeof(DWORD)
                && ReadFile(*File, &Sounds(Index).Format, sizeof(INT), &BytesRead, 0)
                && BytesRead == sizeof(INT);
            if (!Sounds(Index).Sound || !bRead)
                Sounds.Remove(Index);
        }
        LeaveCriticalSection(&Section);
        Packages(i).bLoaded = 1;
    }
    return 1;
}

// FSoundPackageFiles::Open: returns the reader of a packaged sound, or opens its own .wav file.
INT FSoundPackageFiles::Open(USound *Sound)
{
    INT Index;
    for (Index = 0; Index < Sounds.Num(); Index++) {
        if (Sounds(Index).Sound == Sound)
            break;
    }
    if (Index == Sounds.Num()) {
        FString Filename(L"..\\packages\\sounds\\");
        Filename = Filename + Sound->GetName() + L".wav";
        HANDLE File = TCHAR_CALL_OS(CreateFileW(*Filename, GENERIC_READ, FILE_SHARE_READ, 0,
            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0), CreateFileA(TCHAR_TO_ANSI(*Filename),
            GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0));
        if (File != INVALID_HANDLE_VALUE)
            return (INT)File + FIRST_FILE_ID;
        return 0;
    }
    INT i = FindFreeReader();
    if (i < 0)
        return 0;
    Readers[i].SoundIndex = Index;
    Readers[i].bFree = 0;
    Readers[i].Position = Sounds(Index).DataStart;
    if (Sounds(Index).Format == SOUNDFORMAT_Vorbis) {
        Readers[i].Decoder = new OggVorbis_File;
        Readers[i].Source = new FVorbisSource;
        Readers[i].Source->File = SoundFile;
        Readers[i].Source->Start = Readers[i].Position;
        Readers[i].Source->End = Sounds(Readers[i].SoundIndex).DataEnd;
        Readers[i].Source->Position = Readers[i].Position;
        ov_open_callbacks(Readers[i].Source, Readers[i].Decoder, 0, 0, VorbisCallbacks);
    }
    return i + 1;
}

// FSoundPackageFiles::Seek: moves a reader within its sound; returns the new offset.
DWORD FSoundPackageFiles::Seek(INT Id, DWORD Offset)
{
    // A .wav file has a header of 0x2c bytes before its samples.
    if (Id > NUM_READERS)
        return SetFilePointer((HANDLE)(Id - FIRST_FILE_ID), Offset + 0x2c, 0, FILE_BEGIN);
    if (Sounds(Readers[Id - 1].SoundIndex).Format == SOUNDFORMAT_Vorbis)
        ov_raw_seek(Readers[Id - 1].Decoder, Offset);
    Readers[Id - 1].Position = Sounds(Readers[Id - 1].SoundIndex).DataStart + Offset;
    if (Readers[Id - 1].Position > Sounds(Readers[Id - 1].SoundIndex).DataEnd)
        Readers[Id - 1].Position = Sounds(Readers[Id - 1].SoundIndex).DataEnd;
    return Readers[Id - 1].Position - Sounds(Readers[Id - 1].SoundIndex).DataStart;
}

// FSoundPackageFiles::ReadHeader: appends the sound's wave header to an array.
DWORD FSoundPackageFiles::ReadHeader(INT Id, TArray<BYTE> &Data)
{
    DWORD BytesRead;
    if (Id > NUM_READERS) {
        HANDLE File = (HANDLE)(Id - FIRST_FILE_ID);
        SetFilePointer(File, 0, 0, FILE_BEGIN);
        Data.Add(0x2c);
        ReadFile(File, &Data(0), 0x2c, &BytesRead, 0);
        return BytesRead;
    }
    if (Sounds(Readers[Id - 1].SoundIndex).Format != SOUNDFORMAT_Vorbis
        && SoundFile != INVALID_HANDLE_VALUE) {
        EnterCriticalSection(&Section);
        SetFilePointer(SoundFile, Sounds(Readers[Id - 1].SoundIndex).Start, 0, FILE_BEGIN);
        INT Size = Sounds(Readers[Id - 1].SoundIndex).DataStart
            - Sounds(Readers[Id - 1].SoundIndex).Start;
        Data.Add(Size);
        BOOL bRead = ReadFile(SoundFile, &Data(0), Size, &BytesRead, 0);
        LeaveCriticalSection(&Section);
        if (bRead && Size == BytesRead)
            return Size;
    }
    return 0;
}

// FSoundPackageFiles::GetInfo: describes a Vorbis sound.
void FSoundPackageFiles::GetInfo(INT Id, _WORD *Channels, DWORD *Rate, FLOAT *Duration)
{
    vorbis_info *Info = ov_info(Readers[Id - 1].Decoder, -1);
    *Channels = Info->channels;
    *Rate = Info->rate;
    *Duration = ov_time_total(Readers[Id - 1].Decoder, -1);
}

// FSoundPackageFiles::Read: reads the next samples; returns how many bytes there are.
DWORD FSoundPackageFiles::Read(INT Id, BYTE *Buffer, DWORD Count, BYTE Part, BYTE Parts)
{
    DWORD Bytes = Count / Parts;
    DWORD BytesRead;
    if (Id > NUM_READERS) {
        ReadFile((HANDLE)(Id - FIRST_FILE_ID), Buffer, Count, &BytesRead, 0);
        return BytesRead;
    }
    if (SoundFile == INVALID_HANDLE_VALUE)
        return 0;
    if (Sounds(Readers[Id - 1].SoundIndex).Format == SOUNDFORMAT_Vorbis) {
        DWORD Total = 0;
        while (Total < Count) {
            INT Bitstream;
            BytesRead = ov_read(Readers[Id - 1].Decoder, (char *)Buffer + Total, Count - Total, 0,
                2, 1, &Bitstream);
            if (!BytesRead)
                break;
            Total += BytesRead;
        }
        return Total;
    }
    if (Readers[Id - 1].Position + (Parts - Part) * Bytes
        > Sounds(Readers[Id - 1].SoundIndex).DataEnd)
        Bytes = (Sounds(Readers[Id - 1].SoundIndex).DataEnd - Readers[Id - 1].Position)
            / (Parts - Part);
    EnterCriticalSection(&Section);
    if (SoundFile == INVALID_HANDLE_VALUE)
        return 0;
    SetFilePointer(SoundFile, Readers[Id - 1].Position, 0, FILE_BEGIN);
    if (!ReadFile(SoundFile, Buffer, Bytes, &BytesRead, 0) || Bytes != BytesRead) {
        memset(Buffer, 0, Bytes);
        BytesRead = Bytes;
    }
    Readers[Id - 1].Position += BytesRead;
    LeaveCriticalSection(&Section);
    return BytesRead;
}

// Scaffolding for the link, not part of the units.
void Escape(FMalloc **Allocator);
inline void *operator new(unsigned int, void *Place) { return Place; }
void Driver_Worker(FSoundPackageFiles *First, FSoundPackageFiles *Second)
{
    First->~FSoundPackageFiles();
    Second->~FSoundPackageFiles();
}
void Driver_Construct(void *First, void *Second)
{
    new (First) FSoundPackageFiles;
    new (Second) FSoundPackageFiles;
}
void Driver_Paths(FSoundPackageFiles *Files, FString *A, FString *B)
{
    Escape(&GMalloc);
    Files->SetPath(*A);
    Files->SetPath(*B);
    Files->AddFolder(*A);
    Files->AddFolder(*B);
    Files->ReadPackages();
    Files->ReadPackages();
}
void Driver_OpenFile(FSoundPackageFiles *Files, HANDLE *A, HANDLE *B)
{
    Files->OpenFile(A, 1);
    Files->OpenFile(B, 0);
}
void Driver_Load(FSoundPackageFiles *Files, FString *A, FString *B)
{
    Escape(&GMalloc);
    Files->LoadPackage(*A);
    Files->LoadPackage(*B);
}
INT Driver_Open(FSoundPackageFiles *Files, USound *A, USound *B)
{
    Escape(&GMalloc);
    return Files->Open(A) + Files->Open(B);
}
DWORD Driver_Read(FSoundPackageFiles *Files, INT Id, DWORD Value, BYTE *Buffer, TArray<BYTE> *Data,
    _WORD *Channels, DWORD *Rate, FLOAT *Duration)
{
    Escape(&GMalloc);
    Files->GetInfo(Id, Channels, Rate, Duration);
    Files->GetInfo(Id + 1, Channels, Rate, Duration);
    return Files->Seek(Id, Value) + Files->Seek(Id + 1, Value) + Files->ReadHeader(Id, *Data)
        + Files->ReadHeader(Id + 1, *Data) + Files->Read(Id, Buffer, Value, 1, 2)
        + Files->Read(Id + 1, Buffer, Value, (BYTE)Id, (BYTE)Value);
}
