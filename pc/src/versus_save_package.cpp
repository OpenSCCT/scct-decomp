// versus_save_package.cpp -- writes a package and everything it exports to a file

#include "versus_save_package.h"

// The shipped editor warns here. The game leaves the text and the call out and keeps the test.
#define EditorWarning(Format, Text) ((void)0)

// UObject::SavePackage
UBOOL UObject::SavePackage(UObject *InOuter, UObject *Base, DWORD TopLevelFlags,
                           const TCHAR *Filename, FOutputDevice *Error, ULinkerLoad *Conform)
{
    if (InOuter && InOuter->IsA(UPackage::StaticClass()))
        ((UPackage *)InOuter)->PackageFlags |= 1;

    // The temporary file goes beside the package.
    TCHAR TempFilename[256];
    appStrncpy(TempFilename, Filename, ARRAY_COUNT(TempFilename));
    INT c = appStrlen(TempFilename);
    while (c > 0 && TempFilename[c - 1] != PATH_SEPARATOR[0] && TempFilename[c - 1] != '/'
           && TempFilename[c - 1] != ':')
        c--;
    TempFilename[c] = 0;
    appStrcat(TempFilename, L"Save.tmp");

    GWarn->StatusUpdatef(0, 0, L"Saving file %s...", Filename);
    UBOOL Success = 0;
    ResetLoaders(InOuter, 0, 1);

    {
        for (FObjectWalker It; It; ++It)
            It->ObjectFlags &= ~(RF_TagImp | RF_TagExp | RF_LoadContextFlags);
        for (INT i = 0; i < FName::GetMaxNames(); i++)
            if (FName::GetEntry(i))
                FName::GetEntry(i)->Flags &= ~(RF_TagImp | RF_TagExp | RF_LoadContextFlags);
    }

    {
        FArchiveSaveTagExports Ar(InOuter);
        if (Base)
            Ar << Base;
        for (FObjectWalker It; It; ++It) {
            UObject *Obj = *It;
            if ((Obj->GetFlags() & TopLevelFlags) && Obj->IsInside(InOuter))
                Ar << Obj;
        }
    }

    ULinkerSave *Linker = 0;
    try {
        if (appStrstr(Filename, L".sdc") || appStrstr(Filename, L"-i.utc"))
            Linker = new(GObjTransientPkg) ULinkerSave(InOuter, TempFilename, 1);
        else
            Linker = new(GObjTransientPkg) ULinkerSave(InOuter, TempFilename, 0);

        {
            for (FObjectWalker It; It; ++It) {
                if (It->GetFlags() & RF_TagExp) {
                    FArchiveSaveTagImports ImportAr(Linker, It->GetFlags() & RF_LoadContextFlags);
                    It->Serialize(ImportAr);
                    UObject *Class = It->GetClass();
                    ImportAr << Class;
                    if (It->IsInside(GObjTransientPkg))
                        EditorWarning(L"Transient object imported: %s", It->GetFullName());
                }
            }
        }

        {
            for (FObjectWalker It; It; ++It) {
                UObject *Obj = *It;
                if (Obj->GetFlags() & (RF_TagExp | RF_TagImp)) {
                    Obj->GetFName().SetFlags(RF_TagExp | RF_LoadContextFlags);
                    if (Obj->GetOuter())
                        Obj->GetOuter()->GetFName().SetFlags(RF_TagExp | RF_LoadContextFlags);
                    if (Obj->GetFlags() & RF_TagImp) {
                        Obj->GetClass()->GetFName().SetFlags(RF_TagExp | RF_LoadContextFlags);
                        Obj->Class->GetOuter()->GetFName().SetFlags(
                            RF_TagExp | RF_LoadContextFlags);
                        if (!(Obj->GetFlags() & RF_Public)) {
                            GWarn->Logf(L"Referencers of %s:", Obj->GetFullName());
                            for (FObjectWalker RefIt; RefIt; ++RefIt) {
                                FReferenceCountArchive ArFind(*It, *RefIt);
                                if (ArFind.Count)
                                    GWarn->Logf(L"   %s", RefIt->GetFullName());
                            }
                            appThrowf(
                                L"Can't save %s: Graph is linked to external private object %s",
                                Filename, Obj->GetFullName());
                        }
                    }
                }
            }
        }

        if (Conform) {
            Linker->Summary.Guid = Conform->Summary.Guid;
            Linker->Summary.Generations = Conform->Summary.Generations;
        } else {
            Linker->Summary.Guid = appCreateGuid();
            Linker->Summary.Generations = TArray<FGenerationInfo>();
        }
        new(Linker->Summary.Generations) FGenerationInfo(0, 0);
        *Linker << Linker->Summary;
        Linker->Summary.NameOffset = Linker->Tell();

        // The names, in the order of the package this one has to match.
        for (INT i = 0; i < FName::GetMaxNames(); i++)
            if (FName::GetEntry(i)) {
                FName Name((EName)i);
                if (Name.GetFlags() & RF_TagExp)
                    Linker->NameMap.AddItem(Name);
            }
        {
            INT FirstSort = 0;
            GTempSave = Linker;
            if (Conform) {
                for (INT j = 0; j < Conform->NameMap.Num(); j++) {
                    INT Index = Linker->NameMap.FindItemIndex(Conform->NameMap(j));
                    if (Conform->NameMap(j) == FName(NAME_None) || Index == INDEX_NONE) {
                        Linker->NameMap.Add();
                        Linker->NameMap.Last() = Linker->NameMap(j);
                    } else {
                        Exchange(Linker->NameMap(j), Linker->NameMap(Index));
                    }
                    Linker->NameMap(j) = Conform->NameMap(j);
                }
                FirstSort = Conform->NameMap.Num();
            }
            appQsort(&Linker->NameMap(FirstSort), Linker->NameMap.Num() - FirstSort,
                     sizeof(Linker->NameMap(0)), LinkerNameSort);
        }
        Linker->Summary.NameCount = Linker->NameMap.Num();
        for (INT i = 0; i < Linker->NameMap.Num(); i++) {
            *Linker << *FName::GetEntry(Linker->NameMap(i).GetIndex());
            Linker->NameIndices(Linker->NameMap(i).GetIndex()) = i;
        }

        // The imports.
        {
            for (FObjectWalker It; It; ++It)
                if (It->GetFlags() & RF_TagImp)
                    new(Linker->ImportMap) FObjectImport(*It);
        }
        Linker->Summary.ImportCount = Linker->ImportMap.Num();
        GTempSave = Linker;
        appQsort(&Linker->ImportMap(0), Linker->ImportMap.Num(), sizeof(Linker->ImportMap(0)),
                 LinkerImportSort);

        // The exports, in the order of the package this one has to match.
        {
            for (FObjectWalker It; It; ++It)
                if (It->GetFlags() & RF_TagExp)
                    new(Linker->ExportMap) FObjectExport(*It);
        }
        {
            INT FirstSort = 0;
            if (Conform) {
                TArray<FObjectExport> Orig = Linker->ExportMap;
                Linker->ExportMap.Empty(Linker->ExportMap.Num());
                TArray<BYTE> Used;
                Used.AddZeroed(Orig.Num());
                TMap<FString, INT> Map;
                {
                    for (INT i = 0; i < Orig.Num(); i++)
                        Map.Set(Orig(i).Object->GetFullName(), i);
                }
                {
                    for (INT i = 0; i < Conform->ExportMap.Num(); i++) {
                        INT *Index = Map.Find(
                            Conform->GetEntryPath(i, Linker->LinkerRoot->GetPathName()));
                        if (Index) {
                            new(Linker->ExportMap) FObjectExport(Orig(*Index));
                            Used(*Index) = 1;
                        } else
                            new(Linker->ExportMap) FObjectExport(0);
                    }
                }
                FirstSort = Conform->ExportMap.Num();
                {
                    for (INT i = 0; i < Used.Num(); i++)
                        if (!Used(i))
                            new(Linker->ExportMap) FObjectExport(Orig(i));
                }
            }
            appQsort(&Linker->ExportMap(FirstSort), Linker->ExportMap.Num() - FirstSort,
                     sizeof(Linker->ExportMap(0)), LinkerExportSort);
            Linker->Summary.ExportCount = Linker->ExportMap.Num();
        }

        // The indices by which the file refers to objects.
        for (INT i = 0; i < Linker->ExportMap.Num(); i++)
            if (Linker->ExportMap(i).Object)
                Linker->ObjectIndices(Linker->ExportMap(i).Object->GetIndex()) = i + 1;
        for (INT i = 0; i < Linker->ImportMap.Num(); i++)
            Linker->ObjectIndices(Linker->ImportMap(i).XObject->GetIndex()) = -i - 1;

        // The objects.
        for (INT i = 0; i < Linker->ExportMap.Num(); i++) {
            FObjectExport &Export = Linker->ExportMap(i);
            if (Export.Object) {
                if (!Export.Object->IsA(UClass::StaticClass()))
                    Export.ClassIndex =
                        (short)Linker->ObjectIndices(Export.Object->GetClass()->GetIndex());
                if (Export.Object->IsA(UStruct::StaticClass())) {
                    UStruct *Struct = (UStruct *)Export.Object;
                    if (Struct->SuperField)
                        Export.SuperIndex =
                            (short)Linker->ObjectIndices(Struct->SuperField->GetIndex());
                }
                if (Export.Object->GetOuter() != InOuter)
                    Export.PackageIndex =
                        (short)Linker->ObjectIndices(Export.Object->GetOuter()->GetIndex());
                Export.SerialOffset = Linker->Tell();
                Export.Object->Serialize(*Linker);
                Export.SerialSize = Linker->Tell() - Linker->ExportMap(i).SerialOffset;
            }
        }

        // The tables.
        Linker->Summary.ImportOffset = Linker->Tell();
        for (INT i = 0; i < Linker->ImportMap.Num(); i++) {
            FObjectImport &Import = Linker->ImportMap(i);
            if (Import.XObject->GetOuter())
                Import.PackageIndex =
                    (short)Linker->ObjectIndices(Import.XObject->GetOuter()->GetIndex());
            *Linker << Import;
        }
        Linker->Summary.ExportOffset = Linker->Tell();
        for (INT i = 0; i < Linker->ExportMap.Num(); i++)
            *Linker << Linker->ExportMap(i);

        GWarn->StatusUpdatef(0, 0, L"Closing");
        Linker->Summary.Generations.Last().ExportCount = Linker->Summary.ExportCount;
        Linker->Summary.Generations.Last().NameCount = Linker->Summary.NameCount;
        Linker->Seek(0);
        *Linker << Linker->Summary;
        Success = 1;
    } catch (const TCHAR *Err) {
        GFileManager->Delete(TempFilename, 0, 0);
        Error->Logf(NAME_Warning, L"%s", Err);
    }

    if (Linker)
        delete Linker;
    if (Success) {
        TCHAR Path[256 - 6];
        INT Index;
        if (GPlatformInfo->PlatformFiles.FindItem(Filename, Index)
            && GPlatformInfo->Platform > 0) {
            switch (GPlatformInfo->Platform) {
            case 1:
                appStrcpy(Path, L"PSX2");
                break;
            case 2:
                appStrcpy(Path, L"XBOX");
                break;
            case 3:
                appStrcpy(Path, L"_PC_");
                break;
            }
            GFileManager->MakeDirectory(Path, 0);
            appStrcat(Path, L"/");
            appStrcat(Path, Filename);
        } else
            appStrcpy(Path, Filename);
        if (!GFileManager->Move(Path, TempFilename, 1, 0, 0)) {
            GFileManager->Delete(TempFilename, 0, 0);
            GWarn->Logf(L"Error saving '%s'", Filename);
            Success = 0;
        }
    }
    return Success;
}
