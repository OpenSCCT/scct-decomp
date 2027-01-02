// linker_save_lifetime.cpp -- how the writer of a package file is made by its class and deleted
#include "conditional_destroy.h"
#include "linker.h"

// The constructor and the destructor of ULinker are functions of their own (0x3dee10, 0x3ded10).
// VIEW: part of ULinker, to be joined with linker.h
class ULinkerBase : public UObject {
public:
    ULinkerBase();
    virtual ~ULinkerBase();

    void Serialize(FArchive &Ar);

    UObject              *LinkerRoot;       // 0x28
    FPackageFileSummary   Summary;          // 0x2c
    TArray<FName>         NameMap;          // 0x70
    TArray<FObjectImport> ImportMap;        // 0x7c
    TArray<FObjectExport> ExportMap;        // 0x88
    INT                   Success;          // 0x94
    FString               Filename;         // 0x98
    DWORD                 ContextFlags;     // 0xa4
};

// VIEW: part of ULinkerSave, to be joined with linker.h
class UFileSaver : public ULinkerBase, public FArchive {
public:
    UFileSaver();
    virtual ~UFileSaver();

    void Destroy();
    void Serialize(FArchive &Ar);
    void Serialize(void *Data, INT Num);

    FArchive   *Saver;                      // 0xe4
    TArray<INT> ObjectIndices;              // 0xe8
    TArray<INT> NameIndices;                // 0xf4
};

// ULinkerSave::ULinkerSave (0x3df030): the constructor that the class calls. It opens no file.
UFileSaver::UFileSaver() {}

// ULinkerSave::~ULinkerSave (0x3df130)
UFileSaver::~UFileSaver()
{
    ConditionalDestroy();
}
