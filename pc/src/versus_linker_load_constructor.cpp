// versus_linker_load_constructor.cpp -- opening a package file for loading
#include "versus_linker_tables.h"

// L"Aborted". FAKEMATCH: the original is the literal, which retail keeps apart from its equal.
extern TCHAR OldVersionAborted[];

inline FString::~FString()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// The slot of an object in a linker's export hash.
inline INT HashNames(FName ClassName, FName ClassPackage, FName ObjectName)
{
    return (ClassName.GetIndex() * 7 + ClassPackage.GetIndex() * 31 + ObjectName.GetIndex()) & 255;
}

// FAKEMATCH: the original is a plain FArray::Add (0x44e0), which the link expands in the later loops
// and calls in the first one.
class FCalledArray : public FArray {
public:
    INT Add(INT Count, INT ElementSize);
};

// ULinkerLoad::ULinkerLoad: opens the package, reads its tables and registers the linker.
ULinkerLoad::ULinkerLoad(UObject *InParent, const TCHAR *InFilename, DWORD InLoadFlags)
    : ULinker(InParent, InFilename), LoadFlags(InLoadFlags)
{
    FString Name(InFilename);
    // A name that ends in "c" is opened through the cache.
    if (Name(Name.Len() - 1) == 'c')
        Loader = GFileManager->CreateFileReader(InFilename, 0, GError, 1);
    else
        Loader = GFileManager->CreateFileReader(InFilename, 0, GError, 0);
    if (!Loader)
        appThrowf(L"Error opening file");

    for (INT Other = 0; Other < GObjLoaders.Num(); Other++) {
        ULinkerLoad *Loaded = GObjLoaders(Other);
        if (Loaded->LinkerRoot == LinkerRoot)
            appThrowf(L"Linker for '%s' already exists", LinkerRoot->GetName());
    }

    GWarn->StatusUpdatef(0, 0, L"Loading file %s...", *Name);

    ArVer = PACKAGE_FILE_VERSION;
    ArLicenseeVer = 0;
    ArIsLoading = ArIsPersistent = 1;
    ArForEdit = 0;
    ArForClient = 1;
    ArForServer = 1;

    *(FArchive *)this << Summary;
    ArVer = Summary.GetFileVersion();
    ArLicenseeVer = Summary.GetFileVersionLicensee();
    if (UPackage *Package = Cast<UPackage>(LinkerRoot))
        Package->PackageFlags = Summary.PackageFlags;

    if (Summary.Tag != PACKAGE_FILE_TAG) {
        GWarn->Logf(L"The file '%s' contains unrecognizable data", *Name);
        throw L"Aborted";
    }
    if (Summary.GetFileVersion() < PACKAGE_MIN_VERSION)
        if (!GWarn->YesNof(L"The file %s was saved by a previous version which is not backwards "
                            L"compatible with this one.  Reading it will likely fail, and may cause a "
                            L"crash. Do you want to try anyway?", *Name))
            throw OldVersionAborted;

    ImportMap.Empty(Summary.ImportCount);
    ExportMap.Empty(Summary.ExportCount);
    NameMap.Empty(Summary.NameCount);

    if (Summary.NameCount > 0) {
        Seek(Summary.NameOffset);
        for (INT i = 0; i < Summary.NameCount; i++) {
            FNameEntry NameEntry;
            *(FArchive *)this << NameEntry;
            if (NameEntry.Flags & ContextFlags) {
                FName Name(NameEntry.Name, FNAME_Add);
                Name.SetFlags(RF_LoadedName);
                NameMap(((FCalledArray &)NameMap).Add(1, sizeof(FName))) = Name;
            } else {
                NameMap(((FCalledArray &)NameMap).Add(1, sizeof(FName))) = NAME_None;
            }
        }
    }
    Tell();

    if (Summary.ImportCount > 0) {
        Seek(Summary.ImportOffset);
        for (INT i = 0; i < Summary.ImportCount; i++)
            *(FArchive *)this << *new(ImportMap) FObjectImport;
    }
    if (Summary.ExportCount > 0) {
        Seek(Summary.ExportOffset);
        for (INT i = 0; i < Summary.ExportCount; i++)
            *(FArchive *)this << *new(ExportMap) FObjectExport;
    }

    for (INT Slot = 0; Slot < 256; Slot++)
        ExportHash[Slot] = -1;
    for (INT i = 0; i < ExportMap.Num(); i++) {
        INT iHash = HashNames(ExportClassName(i), ExportClassPackage(i), ExportMap(i).ObjectName);
        ExportMap(i).HashNext = ExportHash[iHash];
        ExportHash[iHash] = i;
    }

    GObjLoaders(GObjLoaders.Add()) = this;
    if (!(LoadFlags & LOAD_NoVerify))
        Verify();
    Success = 1;
}

// Scaffolding for the link, not part of the unit.
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Mem) { return Mem; }

void Driver_LinkerLoadConstructor(void *Memory, UObject *Root, const TCHAR *Filename, DWORD Flags)
{
    new((EInternal *)Memory) ULinkerLoad(Root, Filename, Flags);
}
