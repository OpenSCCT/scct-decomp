// module_package.cpp -- files that are packed behind the end of another file. All names here are invented.
#include "app_text.h"
#include "array_archive.h"
#include "module_package.h"

// FFileManagerPacked::FFileManagerPacked: remembers where to look
FFileManagerPacked::FFileManagerPacked(FFileManager *InNext, const TCHAR *InFilename, UBOOL bInCheckProgram)
    : Next(InNext), Filename(InFilename), Reader(0), Current(0), bCheckProgram(bInCheckProgram)
{
}

// FFileManagerPacked::CreateFileWriter: nothing is written into the packed files
FArchive *FFileManagerPacked::CreateFileWriter(const TCHAR *Name, DWORD Flags, FOutputDevice *Error)
{
    return Next->CreateFileWriter(Name, Flags, Error);
}

// FFileManagerPacked::Delete: leaves it to the next manager
UBOOL FFileManagerPacked::Delete(const TCHAR *Name, UBOOL RequireExists, UBOOL EvenReadOnly)
{
    return Next->Delete(Name, RequireExists, EvenReadOnly);
}

// FFileManagerPacked::Copy: leaves it to the next manager
UBOOL FFileManagerPacked::Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly,
                               UBOOL Attributes, FileCopyProgress Progress, INT Unused)
{
    return Next->Copy(Dest, Src, Replace, EvenIfReadOnly, Attributes, Progress, Unused);
}

// FFileManagerPacked::Move: leaves it to the next manager
UBOOL FFileManagerPacked::Move(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly,
                               UBOOL Attributes)
{
    return Next->Move(Dest, Src, Replace, EvenIfReadOnly, Attributes);
}

// FFileManagerPacked::GetFileTime: leaves it to the next manager
unsigned __int64 FFileManagerPacked::GetFileTime(const TCHAR *Name)
{
    return Next->GetFileTime(Name);
}

// FFileManagerPacked::VirtualSlot9: leaves it to the next manager
INT FFileManagerPacked::VirtualSlot9(INT A)
{
    return Next->VirtualSlot9(A);
}

// FFileManagerPacked::VirtualSlot10: leaves it to the next manager
INT FFileManagerPacked::VirtualSlot10(INT A, INT B)
{
    return Next->VirtualSlot10(A, B);
}

// FFileManagerPacked::MakeDirectory: leaves it to the next manager
UBOOL FFileManagerPacked::MakeDirectory(const TCHAR *Path, UBOOL Tree)
{
    return Next->MakeDirectory(Path, Tree);
}

// FFileManagerPacked::DeleteDirectory: leaves it to the next manager
UBOOL FFileManagerPacked::DeleteDirectory(const TCHAR *Path, UBOOL RequireExists, UBOOL Tree)
{
    return Next->DeleteDirectory(Path, RequireExists, Tree);
}

// FFileManagerPacked::SetDefaultDirectory: leaves it to the next manager
UBOOL FFileManagerPacked::SetDefaultDirectory(const TCHAR *Path)
{
    return Next->SetDefaultDirectory(Path);
}

// FFileManagerPacked::FileExists: leaves it to the next manager
UBOOL FFileManagerPacked::FileExists(const TCHAR *Name, INT A)
{
    return Next->FileExists(Name, A);
}

// FFileManagerPacked::VirtualSlot20: leaves it to the next manager
INT FFileManagerPacked::VirtualSlot20(INT A, INT B)
{
    return Next->VirtualSlot20(A, B);
}

// FFileManagerPacked::VirtualSlot21: leaves it to the next manager
INT FFileManagerPacked::VirtualSlot21(INT A, INT B, INT C)
{
    return Next->VirtualSlot21(A, B, C);
}

// FFileManagerPacked::VirtualSlot27: leaves it to the next manager
INT FFileManagerPacked::VirtualSlot27(INT A, INT B, INT C)
{
    return Next->VirtualSlot27(A, B, C);
}

// FFileManagerPacked::CreateFileReader: opens a packed file, or one of the next manager
FArchive *FFileManagerPacked::CreateFileReader(const TCHAR *Name, DWORD Flags, FOutputDevice *Error)
{
    FPackedFile *File = FindPackedFile(Name);
    return File ? new(L"new") FArchivePackedReader(this, File->Offset, File->Size)
                : Next->CreateFileReader(Name, Flags, Error);
}

// FArchivePackedReader::Tell: the position in the packed file
INT FArchivePackedReader::Tell()
{
    return Pos;
}

// FArchivePackedReader::TotalSize: the size of the packed file
INT FArchivePackedReader::TotalSize()
{
    return Size;
}

// FArchivePackedReader::Seek: moves the reader of the whole file only when this packed file has it
void FArchivePackedReader::Seek(INT Position)
{
    Pos = Position;
    if (Manager->Current == this)
        Manager->Reader->Seek(Offset + Position);
}

// FArchivePackedReader::Serialize: reads from the whole file, after taking its position over
void FArchivePackedReader::Serialize(void *Data, INT Num)
{
    if (Manager->Current != this) {
        Manager->Current = this;
        Manager->Reader->Seek(Offset + Pos);
    }
    Manager->Reader->Serialize(Data, Num);
    Pos += Num;
}

// NormalizePackedName: the name under which a file is packed, with its folder in front
FString NormalizePackedName(const TCHAR *Name)
{
    return Name[0] == '.' && Name[1] == '.' && (Name[2] == '\\' || Name[2] == '/')
        ? FString(Name + 3)
        : FString(L"System") * Name;
}

// NormalizePackedCharacter: capital letters and slashes, so that the forms of a name compare equal
inline TCHAR NormalizePackedCharacter(TCHAR Ch)
{
    return Ch == '\\' ? '/' : appToUpper(Ch);
}

// MatchPackedName: whether a name fits a pattern with stars. Case and the kind of slash make no difference.
UBOOL MatchPackedName(const TCHAR *Pattern, const TCHAR *Name)
{
    TCHAR Ch;
    while ((Ch = *Pattern) != '*') {
        if (NormalizePackedCharacter(*Name) != NormalizePackedCharacter(Ch))
            return 0;
        if (!Ch)
            return 1;
        Pattern++;
        Name++;
    }
    do {
        if (MatchPackedName(Pattern + 1, Name))
            return 1;
    } while (*Name++);
    return 0;
}

inline FString Wrap(const TCHAR *Name) { return NormalizePackedName(Name); }
// FFileManagerPacked::FindPackedFile: the entry of a packed file, or 0
FPackedFile *FFileManagerPacked::FindPackedFile(const TCHAR *Name)
{
    FString PackedName = Wrap(Name);
    for (INT i = 0; i < Table.Files.Num(); i++)
        if (MatchPackedName(*PackedName, *Table.Files(i).Filename))
            return &Table.Files(i);
    return 0;
}

// FFileManagerPacked::FileSize: the size of a packed file, or of one of the next manager
INT FFileManagerPacked::FileSize(const TCHAR *Name)
{
    FPackedFile *File = FindPackedFile(Name);
    if (File)
        return File->Size;
    return Next->FileSize(Name);
}

// FFileManagerPacked::GetDefaultDirectory: leaves it to the next manager
FString FFileManagerPacked::GetDefaultDirectory()
{
    return Next->GetDefaultDirectory();
}

// FFileManagerPacked::Shutdown: forgets the packed files
void FFileManagerPacked::Shutdown()
{
    Table.Files.Empty();
}

// FFileManagerPacked::FindFiles: leaves it to the next manager
TArray<FString> FFileManagerPacked::FindFiles(const TCHAR *Name, UBOOL bFiles, UBOOL Directories)
{
    return Next->FindFiles(Name, bFiles, Directories);
}

// FFileManagerPacked::Init: reads the table of packed files
void FFileManagerPacked::Init(UBOOL Startup)
{
    Next->Init(Startup);
    Next->FileSize(Filename);
    Reader = Next->CreateFileReader(Filename, 0, GNull);
    INT Size = Reader->TotalSize();
    Size -= 20;
    Reader->Seek(Size);
    *Reader << Table;
    if (bCheckProgram && FString(Filename).Right(4) != L".exe") {
        Reader->Seek(0);
        BYTE Buffer[16384];
        for (INT Pos = 0; Pos < Size; Pos += sizeof(Buffer))
            Reader->Serialize(Buffer, Min(Size - Pos, (INT)sizeof(Buffer)));
    }
    Reader->Seek(Table.TableOffset);
    *Reader << Table.Files;
}

// The table without its array, in the order of the members
FArchive &operator<<(FArchive &Ar, FPackedFileTable &Table)
{
    return Ar << Table.Tag << Table.TableOffset << Table.FileSize << Table.Version << Table.Crc;
}

FArchive &operator<<(FArchive &Ar, FString &String);        // 0x3ce480

// One entry of the table, in the order of its members
FArchive &operator<<(FArchive &Ar, FPackedFile &File)
{
    return Ar << File.Filename << File.Offset << File.Size << File.Flags;
}
