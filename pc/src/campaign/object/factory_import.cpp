// factory_import.cpp -- finds a factory for a file and lets it make an object
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../core/config_file_text.h"
#include "../core/files.h"
#include "../core/quick_sort.h"
#include "../magma/interface/file_managers.h"
#include "factory.h"
#include "object_iterator.h"

extern UBOOL GUnk_11232798;
bool Unk_10cca290(const TCHAR *Filename);       // 0x3ca290: whether the file lies in one of the platform's folders
const TCHAR *GetLastNamePart(const TCHAR *Name);        // 0x3cb490

// The manager that reads the files at hand. The name is invented.
inline FFileManager *GetFileManager()
{
    return GUsesSecondFileManager || GDeviceCanLoad ? GSecondFileManager : GFileManager;
}

// The order in which UFactory::StaticImportObject tries the factories.
inline INT Compare(UFactory *A, UFactory *B)
{
    return A->AutoPriority - B->AutoPriority;
}

template void Sort<UFactory *>(UFactory **First, INT Num);

// UFactory::StaticImportObject
UObject *StaticImportObject(ULevel *InLevel, UClass *Class, UObject *InOuter, FName Name, DWORD Flags,
                            const TCHAR *InFilename, UObject *Context, UFactory *InFactory, const TCHAR *Parms,
                            FOutputDevice *Warn)
{
    TCHAR Filename[256];
    appStrcpy(Filename, InFilename);
    if (GUnk_11232798 && Unk_10cca290(InFilename)) {
        const TCHAR *Rest = appStrstr(InFilename, L"..\\") + 3;
        appStrcpy(Filename, L"..\\");
        appStrcat(Filename, appDataFolder());
        appStrcat(Filename, Rest);
    }

    TArray<UFactory *> Factories;
    if (InFactory) {
        Factories.AddItem(InFactory);
    } else {
        check(Class);
        for (TObjectIterator<UClass> It; It; ++It) {
            if (It->IsChildOf(UFactory::StaticClass())) {
                UFactory *Default = (UFactory *)It->GetDefaultObject();
                if (Class->IsChildOf(Default->SupportedClass) && Default->AutoPriority >= 0)
                    Factories.AddItem(ConstructObject<UFactory>(*It));
            }
        }
        Sort(&Factories(0), Factories.Num());
    }

    for (INT i = 0; i < Factories.Num(); i++) {
        check(i < Factories.Num());
        UFactory *Factory = Factories(i);
        UObject *Result = 0;
        if (Factory->bCreateNew) {
            if (appStricmp(Filename, L"") == 0) {
                Factory->ParseParms(Parms);
                Result = Factory->FactoryCreateNew(Class, InOuter, Name, Flags, 0, Warn);
            }
        } else if (appStricmp(Filename, L"") != 0) {
            if (Factory->bText) {
                FString Data;
                if (appLoadFileToString(Data, Filename)) {
                    check(Data.Num());
                    const TCHAR *Text = *Data;
                    Factory->ParseParms(Parms);
                    Result = Factory->FactoryCreateText(InLevel, Class, InOuter, Name, Flags, 0,
                                                        GetLastNamePart(Filename), Text, Text + Data.Len(), Warn);
                }
            } else {
                TArray<BYTE> Data;
                if (appLoadFileToArray(Data, Filename, GetFileManager())) {
                    Data.AddItem(0);
                    const BYTE *Bytes = &Data(0);
                    Factory->ParseParms(Parms);
                    Result = Factory->FactoryCreateBinary(Class, InOuter, Name, Flags, 0, GetLastNamePart(Filename),
                                                          Bytes, Bytes + Data.Num() - 1, Warn);
                }
            }
        }
        if (Result) {
            if (!InFactory)
                for (INT j = 0; j < Factories.Num(); j++)
                    delete Factories(j);
            return Result;
        }
    }

    if (!InFactory)
        for (INT j = 0; j < Factories.Num(); j++)
            delete Factories(j);
    Warn->Logf(LocalizeError(L"NoFindImport", L"Core", 0), Filename);
    return 0;
}
