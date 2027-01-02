// linker_lifetimes.cpp -- the constructors and destructors of the classes that read packages
#include "conditional_destroy.h"
#include "linker.h"

// Core.Linker with its destructor (table at 0x11132c88).
// VIEW: part of ULinker, to be joined with linker.h
class ULinkerBase : public UObject {
public:
    ULinkerBase();                                          // 0x3dee10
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

// Core.LinkerLoad with its constructor and destructor (tables at 0x11132d48 and 0x11132ce8).
// VIEW: part of ULinkerLoad, to be joined with linker.h
class UFileLinker : public ULinkerBase, public FArchive {
public:
    UFileLinker();
    virtual ~UFileLinker();

    void Destroy();
    void Serialize(FArchive &Ar);
    void Serialize(void *Data, INT Num);

    DWORD                 LoadFlags;        // 0xe4
    UBOOL                 Verified;         // 0xe8
    INT                   ExportHash[256];  // 0xec
    TArray<FLazyLoader *> LazyLoaders;      // 0x4ec
    FArchive             *Loader;           // 0x4f8
};

// ULinker::~ULinker (0x3ded10)
ULinkerBase::~ULinkerBase()
{
    ConditionalDestroy();
}

// ULinkerLoad::~ULinkerLoad (0x3defa0)
UFileLinker::~UFileLinker()
{
    ConditionalDestroy();
}

// ULinkerLoad::ULinkerLoad (0x3deea0): over memory that holds the defaults of the class
UFileLinker::UFileLinker() {}
