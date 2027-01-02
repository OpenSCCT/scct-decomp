// packed_file_table.cpp -- the table of the files that are packed behind another file. All names here are invented.
#include "app_text.h"
#include "array_archive.h"
#include "module_package.h"

FArchive &operator<<(FArchive &Ar, FString &String);        // 0x3ce480

// Characters end without a destructor, so that the loop over them is left out.
// VIEW: part of TArray, to be joined with containers.h
template<> inline void TArray<TCHAR>::Remove(INT Index, INT Count)
{
    TArrayStorage<TCHAR>::Remove(Index, Count, sizeof(TCHAR));
}

// The new element of the table. This file puts the operator in line, other files call it.
// VIEW: part of operator new(TArray), to be joined with containers.h
template<> inline void *operator new(unsigned int, TArray<FPackedFile> &Array)
{
    INT Index = Array.Add();
    return &Array(Index);
}

// Stores one 32-bit value as it is.
template<class T> inline FArchive &StoreWord(FArchive &Ar, T &Value)
{
    Ar.ByteOrderSerialize(&Value, sizeof(Value));
    return Ar;
}

// VIEW: part of FString, to be joined with containers.h, where Right has a body: this file calls it.
class FPackedFilename : public FString {
public:
    FString Right(INT Count) const;                         // 0x1ceeb0
};

// FFileManagerPacked::Init (0x3d0310): reads the table of packed files
void FFileManagerPacked::Init(UBOOL Startup)
{
    Next->Init(Startup);
    Next->FileSize(Filename);
    Reader = Next->CreateFileReader(Filename, 0, GNull);
    INT Size = Reader->TotalSize();
    Size -= 20;
    Reader->Seek(Size);
    *Reader << Table;
    if (bCheckProgram && ((const FPackedFilename &)FString(Filename)).Right(4) != L".exe") {
        Reader->Seek(0);
        BYTE Buffer[16384];
        for (INT Pos = 0; Pos < Size; Pos += sizeof(Buffer))
            Reader->Serialize(Buffer, Min(Size - Pos, (INT)sizeof(Buffer)));
    }
    Reader->Seek(Table.TableOffset);
    *Reader << Table.Files;
}

// FPackedFileTable operator<< (0x3d0480): the table without its array, in the order of the members
FArchive &operator<<(FArchive &Ar, FPackedFileTable &Table)
{
    StoreWord(Ar, Table.Tag);
    StoreWord(Ar, Table.TableOffset);
    StoreWord(Ar, Table.FileSize);
    StoreWord(Ar, Table.Version);
    return StoreWord(Ar, Table.Crc);
}

// FPackedFile operator<< (0x3d0600): one entry of the table, in the order of its members
FArchive &operator<<(FArchive &Ar, FPackedFile &File)
{
    return StoreWord(StoreWord(StoreWord(Ar << File.Filename, File.Offset), File.Size), File.Flags);
}

// TArray<FPackedFile>::Remove (0x3cf360): the destructor of the table and that of the array (both recorded with
// module_package.cpp) call it
template void TArray<FPackedFile>::Remove(INT Index, INT Count);
