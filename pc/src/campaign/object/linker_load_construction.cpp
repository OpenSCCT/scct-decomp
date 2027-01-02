// linker_load_construction.cpp -- how the class of package readers makes an object over memory
#include "conditional_destroy.h"
#include "linker.h"

// The constructor of ULinker is a function of its own (0x3dee10).
// VIEW: part of ULinker, to be joined with linker.h
class ULinkerBase : public UObject {
public:
    ULinkerBase();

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

// VIEW: part of ULinkerLoad, to be joined with linker.h
class UFileLinker : public ULinkerBase, public FArchive {
public:
    UFileLinker() {}
    static void InternalConstructor(void *Place);

    void Destroy();
    void Serialize(FArchive &Ar);
    void Serialize(void *Data, INT Num);

    DWORD                 LoadFlags;        // 0xe4
    UBOOL                 Verified;         // 0xe8
    INT                   ExportHash[256];  // 0xec
    TArray<FLazyLoader *> LazyLoaders;      // 0x4ec
    FArchive             *Loader;           // 0x4f8
};

// ULinkerLoad::InternalConstructor (0x3dfd60)
void UFileLinker::InternalConstructor(void *Place)
{
    new(Place) UFileLinker;
}
