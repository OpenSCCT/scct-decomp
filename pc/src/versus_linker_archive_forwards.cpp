// versus_linker_archive_forwards.cpp -- the archive functions that a package linker hands on to the
// file it reads or writes
#include "versus_linker_objects.h"
#include "versus_archive_slots.h"

// The part of both linkers in front of their archive half; see versus_linker_tables.h.
class ULinker : public UObject {
public:
    BYTE unk_28[0xa4 - 0x28];
};

class ULinkerLoad : public ULinker, public FArchive {
public:
    virtual void Serialize(void *Data, INT Num);
    virtual INT Tell();
    virtual INT TotalSize();
    virtual void Seek(INT Position);

    BYTE unk_e4[0x4f8 - 0xe4];
    FArchive *Loader;
};

class ULinkerSave : public ULinker, public FArchive {
public:
    virtual void Serialize(void *Data, INT Num);
    virtual INT MapName(FName *Name);
    virtual INT Tell();
    virtual void Seek(INT Position);

    FArchive *Saver;
    TArray<INT> ObjectIndices;
    TArray<INT> NameIndices;
};

// ULinkerLoad::Seek
void ULinkerLoad::Seek(INT Position)
{
    Loader->Seek(Position);
}

// ULinkerLoad::Tell
INT ULinkerLoad::Tell()
{
    return Loader->Tell();
}

// ULinkerLoad::TotalSize
INT ULinkerLoad::TotalSize()
{
    return Loader->TotalSize();
}

// ULinkerLoad::Serialize
void ULinkerLoad::Serialize(void *Data, INT Num)
{
    Loader->Serialize(Data, Num);
}

// ULinkerSave::MapName: the place of a name in the package's own name table.
INT ULinkerSave::MapName(FName *Name)
{
    return NameIndices(Name->GetIndex());
}

// ULinkerSave::Seek
void ULinkerSave::Seek(INT Position)
{
    Saver->Seek(Position);
}

// ULinkerSave::Tell
INT ULinkerSave::Tell()
{
    return Saver->Tell();
}

// ULinkerSave::Serialize
void ULinkerSave::Serialize(void *Data, INT Num)
{
    Saver->Serialize(Data, Num);
}
