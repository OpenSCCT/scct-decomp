// static_exec.cpp -- the object system's console commands
#include "static_exec.h"
#include "../core/array_insert_zeroed.h"
#include "../core/array_add_zeroed.h"

// FAKEMATCH: the original indexes the arrays themselves. The bytes need one more inline call between
// the source and the element here.
template<class T> inline T &ItemAt(TArray<T> &Array, INT Index) { return Array(Index); }

#define STAR_ROW \
    "******************************************************************************************\r\n"

// CompareObjectUsage: sorts objects by the memory they reserve, largest first. Name invented.
int __cdecl CompareObjectUsage(const void *A, const void *B)
{
    return static_cast<const FObjectUsage *>(B)->Max - static_cast<const FObjectUsage *>(A)->Max;
}

// CompareClassUsage: the same for classes. Name invented.
int __cdecl CompareClassUsage(const void *A, const void *B)
{
    return static_cast<const FClassUsage *>(B)->Max - static_cast<const FClassUsage *>(A)->Max;
}

// WriteText: writes a line of text to a file. Name invented.
__forceinline void WriteText(FArchive *File, const ANSICHAR *Text)
{
    File->Serialize((void *)Text, strlen(Text));
}

// appStrlen
inline INT appStrlen(const TCHAR *Text)
{
    return wcslen(Text);
}

// UObject::StaticExec
UBOOL UObject::StaticExec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    const TCHAR *Str = Cmd;

    if (ParseCommand(&Str, L"MEM")) {
        GMalloc->DumpAllocs();
        return 1;
    } else if (ParseCommand(&Str, L"DUMPNATIVES")) {
        return 1;
    } else if (ParseCommand(&Str, L"GET")) {
        TCHAR ClassName[256], PropertyName[256];
        UClass *Class;
        UProperty *Property;
        if (ParseToken(Str, ClassName, 256, 1)
            && (Class = FindObject<UClass>(ANY_PACKAGE, ClassName)) != 0) {
            if (ParseToken(Str, PropertyName, 256, 1)
                && (Property = FindObjectProperty(Class, PropertyName)) != 0) {
                TCHAR Value[256] = L"";
                if (Class->Defaults.Num())
                    Property->ExportText(0, Value, &ItemAt(Class->Defaults, 0), &ItemAt(Class->Defaults, 0), 1);
                Ar.Log(Value);
            } else
                Ar.Logf(NAME_ExecWarning, L"Unrecognized property %s", PropertyName);
        } else
            Ar.Logf(NAME_ExecWarning, L"Unrecognized class %s", ClassName);
        return 1;
    } else if (ParseCommand(&Str, L"SET")) {
        TCHAR ClassName[256], PropertyName[256];
        UClass *Class;
        UProperty *Property;
        if (ParseToken(Str, ClassName, 256, 1)
            && (Class = FindObject<UClass>(ANY_PACKAGE, ClassName)) != 0) {
            if (ParseToken(Str, PropertyName, 256, 1)
                && (Property = FindObjectProperty(Class, PropertyName)) != 0) {
                while (*Str == ' ')
                    Str++;
                GlobalSetProperty(Str, Class, Property, Property->Offset, 1);
            } else
                Ar.Logf(NAME_ExecWarning, L"Unrecognized property %s", PropertyName);
        } else
            Ar.Logf(NAME_ExecWarning, L"Unrecognized class %s", ClassName);
        return 1;
    } else if (ParseCommand(&Str, L"HASHOBJECTINFO")) {
        ParseCommand(&Str, L"VERBOSE");
        INT Longest = 0;
        for (INT i = 0; i < 4096; i++) {
            INT Count = 0;
            for (UObject *Object = GObjHash[i]; Object; Object = Object->HashNext)
                Count++;
            if (Count && Longest < Count)
                Longest = Count;
        }
        return 1;
    } else if (ParseCommand(&Str, L"OBJ")) {
        if (ParseCommand(&Str, L"GARBAGE")) {
            DWORD SavedNoGarbageCollection = GNoGarbageCollection;
            GNoGarbageCollection = 0;
            CollectGarbage(RF_Native);
            GNoGarbageCollection = SavedNoGarbageCollection;
            return 1;
        } else if (ParseCommand(&Str, L"MARK")) {
            for (FObjectIterator It; It; ++It)
                It->SetFlags(RF_Marked);
            return 1;
        } else if (ParseCommand(&Str, L"MARKCHECK")) {
            for (FObjectIterator It; It; ++It)
                ;
            return 1;
        } else if (ParseCommand(&Str, L"REFS")) {
            UClass *Class;
            UObject *Object;
            if (ParseObject<UClass>(Str, L"CLASS=", Class, ANY_PACKAGE)
                && ParseObject(Str, L"NAME=", Class, Object, ANY_PACKAGE)) {
                Ar.Logf(L"");
                Ar.Logf(L"Referencers of %s:", Object->GetFullName());
                for (FObjectIterator It; It; ++It) {
                    FReferenceCountArchive References(Object, *It);
                    if (References.GetCount())
                        Ar.Logf(L"   %s", It->GetFullName());
                }
                Ar.Logf(L"");
                Ar.Logf(L"Shortest reachability from root to %s:", Object->GetFullName());
                TArray<UObject *> Chain = FindReferenceChain_18330(Object);
                for (INT i = 0; i < Chain.Num(); i++)
                    Ar.Logf(L"   %s%s", ItemAt(Chain, i)->GetFullName(),
                        i ? L"" : ItemAt(Chain, 0)->GetFlags() & RF_Native ? L" (native)" : L" (root)");
                if (!Chain.Num())
                    Ar.Logf(L"   (Object is not currently rooted)");
                Ar.Logf(L"");
            }
            return 1;
        } else if (ParseCommand(&Str, L"HASH")) {
            LogNameHashStatistics(Ar);
            for (FObjectIterator It; It; ++It)
                ;
            for (INT i = 0; i < sizeof(GObjHash) / sizeof(GObjHash[0]); i++)
                for (UObject *Object = GObjHash[i]; Object; Object = Object->HashNext)
                    ;
            return 1;
        } else if (ParseCommand(&Str, L"CLASSES")) {
            bool bCountObjects = false;
            if (ParseCommand(&Str, L"SIZE"))
                bCountObjects = true;
            INT ClassCount = 1, ObjectCount = 0, ObjectBytes = 0;
            CountClassTree(UObject::StaticClass(), Ar, 0, &ClassCount, bCountObjects,
                &ObjectCount, &ObjectBytes);
            return 1;
        } else if (ParseCommand(&Str, L"DEPENDENCIES")) {
            UPackage *Package;
            if (ParseObject<UPackage>(Str, L"PACKAGE=", Package, 0)) {
                TArray<UObject *> Excluded;
                for (INT i = 0; i < 16; i++) {
                    TCHAR Match[32];
                    appSprintf(Match, L"EXCLUDE%i=", i);
                    FName Name;
                    if (Parse(Str, Match, Name))
                        Excluded.AddItem(CreatePackage(0, *Name));
                }
                Ar.Logf(L"Dependencies of %s:", Package->GetPathName());
                for (FObjectIterator It; It; ++It)
                    if (It->GetOuter() == Package)
                        FDependencyArchive(Ar, Package, *It, Excluded);
            }
            return 1;
        } else if (ParseCommand(&Str, L"summary")) {
            Ar.Log(L"Objects:");
            Ar.Log(L"");
            UClass *CheckType = 0;
            UPackage *CheckPackage = 0;
            UPackage *InsidePackage = 0;
            ParseObject<UClass>(Str, L"CLASS=", CheckType, ANY_PACKAGE);
            ParseObject<UPackage>(Str, L"PACKAGE=", CheckPackage, 0);
            ParseObject<UPackage>(Str, L"INSIDE=", InsidePackage, 0);

            TArray<FClassUsage> Classes;
            TArray<FObjectUsage> Objects;
            FClassUsage Total;
            for (FObjectIterator It; It; ++It) {
                if ((CheckType && It->IsA(CheckType))
                    || (CheckPackage && It->GetOuter() == CheckPackage)
                    || (InsidePackage && It->IsIn(InsidePackage))
                    || (!CheckType && !CheckPackage && !InsidePackage)) {
                    FObjectSizeArchive Size(*It);
                    INT i;
                    for (i = 0; i < Classes.Num(); i++)
                        if (ItemAt(Classes, i).Class == It->GetClass())
                            break;
                    if (i == Classes.Num())
                        i = Classes.AddItem(FClassUsage(It->GetClass()));
                    if (CheckType || CheckPackage || InsidePackage)
                        new (Objects) FObjectUsage(*It, Size.GetNum(), Size.GetMax());
                    ItemAt(Classes, i).Add(Size);
                    Total.Add(Size);
                }
            }
            Ar.Logf(L"%i Objects (%.3fM / %.3fM)", Total.Count,
                (float)Total.Num / (1024.0 * 1024.0), (float)Total.Max / (1024.0 * 1024.0));
            return 1;
        } else if (ParseCommand(&Str, L"LIST")) {
            TCHAR Filename[64];
            TCHAR Line[256];
            ANSICHAR AnsiLine[256];
            appSprintf(Filename, L"ObjList.log");
            FArchive *File = GFileManager->CreateFileWriter(Filename);
            strcpy(AnsiLine, "Objects :\r\n\r\n");
            WriteText(File, AnsiLine);
            Ar.Log(L"Objects:");
            Ar.Log(L"");
            UClass *CheckType = 0;
            UPackage *CheckPackage = 0;
            UPackage *InsidePackage = 0;
            ParseObject<UClass>(Str, L"CLASS=", CheckType, ANY_PACKAGE);
            ParseObject<UPackage>(Str, L"PACKAGE=", CheckPackage, 0);
            ParseObject<UPackage>(Str, L"INSIDE=", InsidePackage, 0);

            TArray<FClassUsage> Classes;
            TArray<FObjectUsage> Objects;
            FClassUsage Total;
            for (FObjectIterator It; It; ++It) {
                if ((CheckType && It->IsA(CheckType))
                    || (CheckPackage && It->GetOuter() == CheckPackage)
                    || (InsidePackage && It->IsIn(InsidePackage))
                    || (!CheckType && !CheckPackage && !InsidePackage)) {
                    FObjectSizeArchive Size(*It);
                    INT i;
                    for (i = 0; i < Classes.Num(); i++)
                        if (ItemAt(Classes, i).Class == It->GetClass())
                            break;
                    if (i == Classes.Num())
                        i = Classes.AddItem(FClassUsage(It->GetClass()));
                    if (CheckType || CheckPackage || InsidePackage)
                        new (Objects) FObjectUsage(*It, Size.GetNum(), Size.GetMax());
                    ItemAt(Classes, i).Add(Size);
                    Total.Add(Size);
                }
            }

            if (Objects.Num()) {
                qsort(&ItemAt(Objects, 0), Objects.Num(), sizeof(FObjectUsage), CompareObjectUsage);
                appSprintf(Line, L"%60s % 10s % 10s\r\n", L"Object", L"NumBytes", L"MaxBytes");
                WriteText(File, appToAnsi(Line, AnsiLine));
                Ar.Logf(L"%60s % 10s % 10s", L"Object", L"NumBytes", L"MaxBytes");
                for (INT i = 0; i < Objects.Num(); i++) {
                    appSprintf(Line, L"%60s % 10i % 10i\r\n", ItemAt(Objects, i).Object->GetFullName(),
                        ItemAt(Objects, i).Num, ItemAt(Objects, i).Max);
                    WriteText(File, appToAnsi(Line, AnsiLine));
                    Ar.Logf(L"%60s % 10i % 10i", ItemAt(Objects, i).Object->GetFullName(),
                        ItemAt(Objects, i).Num, ItemAt(Objects, i).Max);
                }
                Ar.Log(L"");
            }

            if (Classes.Num()) {
                qsort(&ItemAt(Classes, 0), Classes.Num(), sizeof(FClassUsage), CompareClassUsage);
                appSprintf(Line, L" %30s % 6s % 10s  % 10s\r\n", L"Class", L"Count",
                    L"NumBytes", L"MaxBytes");
                WriteText(File, appToAnsi(Line, AnsiLine));
                Ar.Logf(L" %30s % 6s % 10s  % 10s ", L"Class", L"Count", L"NumBytes",
                    L"MaxBytes");
                for (INT i = 0; i < Classes.Num(); i++) {
                    appSprintf(Line, L" %30s % 6i % 10iK % 10iK\r\n", ItemAt(Classes, i).Class->GetName(),
                        ItemAt(Classes, i).Count, ItemAt(Classes, i).Num / 1024, ItemAt(Classes, i).Max / 1024);
                    WriteText(File, appToAnsi(Line, AnsiLine));
                    Ar.Logf(L" %30s % 6i % 10iK % 10iK", ItemAt(Classes, i).Class->GetName(),
                        ItemAt(Classes, i).Count, ItemAt(Classes, i).Num / 1024, ItemAt(Classes, i).Max / 1024);
                }
                Ar.Log(L"");
            }

            appSprintf(Line, L"%i Objects (%.3fM / %.3fM)\r\n", Total.Count,
                (float)Total.Num / (1024.0 * 1024.0), (float)Total.Max / (1024.0 * 1024.0));
            WriteText(File, appToAnsi(Line, AnsiLine));
            Ar.Logf(L"%i Objects (%.3fM / %.3fM)", Total.Count,
                (float)Total.Num / (1024.0 * 1024.0), (float)Total.Max / (1024.0 * 1024.0));
            delete File;
            return 1;
        } else if (ParseCommand(&Str, L"DETAIL")) {
            TCHAR Filename[64];
            TCHAR Line[256];
            ANSICHAR AnsiLine[256];
            appSprintf(Filename, L"ObjDetail.log");
            FArchive *File = GFileManager->CreateFileWriter(Filename);
            strcpy(AnsiLine, "Details on Objects :\r\n\r\n");
            WriteText(File, AnsiLine);
            UClass *CheckType = 0;
            UPackage *CheckPackage = 0;
            UPackage *InsidePackage = 0;
            ParseObject<UClass>(Str, L"CLASS=", CheckType, ANY_PACKAGE);
            ParseObject<UPackage>(Str, L"PACKAGE=", CheckPackage, 0);
            ParseObject<UPackage>(Str, L"INSIDE=", InsidePackage, 0);

            TArray<FClassUsage> Classes;
            for (FObjectIterator It; It; ++It) {
                if ((CheckType && It->IsA(CheckType))
                    || (CheckPackage && It->GetOuter() == CheckPackage)
                    || (InsidePackage && It->IsIn(InsidePackage))
                    || (!CheckType && !CheckPackage && !InsidePackage)) {
                    FObjectSizeArchive Size(*It);
                    INT i;
                    for (i = 0; i < Classes.Num(); i++)
                        if (ItemAt(Classes, i).Class == It->GetClass())
                            break;
                    if (i == Classes.Num())
                        i = Classes.AddItem(FClassUsage(It->GetClass()));
                    ItemAt(Classes, i).Add(Size);
                }
            }

            if (Classes.Num()) {
                qsort(&ItemAt(Classes, 0), Classes.Num(), sizeof(FClassUsage), CompareClassUsage);
                strcpy(AnsiLine, STAR_ROW);
                WriteText(File, AnsiLine);
                for (INT i = 0; i < Classes.Num(); i++) {
                    appSprintf(Line,
                        L"Class = %30s - Count = %6i - NumBytes = %10iK - MaxBytes = %10iK\r\n",
                        ItemAt(Classes, i).Class->GetName(), ItemAt(Classes, i).Count, ItemAt(Classes, i).Num / 1024,
                        ItemAt(Classes, i).Max / 1024);
                    WriteText(File, appToAnsi(Line, AnsiLine));
                    for (FObjectIterator It; It; ++It) {
                        if (((CheckType && It->IsA(CheckType))
                                || (CheckPackage && It->GetOuter() == CheckPackage)
                                || (InsidePackage && It->IsIn(InsidePackage))
                                || (!CheckType && !CheckPackage && !InsidePackage))
                            && ItemAt(Classes, i).Class == It->GetClass()) {
                            FObjectSizeArchive Size(*It);
                            appSprintf(Line, L" %30s %30s %10.2fK\r\n",
                                ItemAt(Classes, i).Class->GetName(), It->GetName(),
                                Size.GetNum() / 1024.0);
                            WriteText(File, appToAnsi(Line, AnsiLine));
                        }
                    }
                    strcpy(AnsiLine, STAR_ROW);
                    WriteText(File, AnsiLine);
                }
            }
            delete File;
            return 1;
        } else if (ParseCommand(&Str, L"LINKERS")) {
            Ar.Logf(L"Linkers:");
            for (INT i = 0; i < TObjectArrays::Loaders.Num(); i++) {
                ULinker *Linker = static_cast<ULinker *>(TObjectArrays::Loaders(i));
                INT NameSize = 0;
                for (INT j = 0; j < Linker->NameMap.Num(); j++)
                    if (ItemAt(Linker->NameMap, j) != NAME_None)
                        NameSize += sizeof(FNameEntry)
                            - (64 - (appStrlen(*ItemAt(Linker->NameMap, j)) + 1)) * sizeof(TCHAR);
                Ar.Logf(L"%s (%s): Names=%i (%iK/%iK) Imports=%i (%iK) Exports=%i (%iK)"
                    L" Gen=%i Lazy=%i",
                    *Linker->Filename, Linker->LinkerRoot->GetFullName(), Linker->NameMap.Num(),
                    Linker->NameMap.Num() * sizeof(FName) / 1024, NameSize / 1024,
                    Linker->ImportMap.Num(),
                    Linker->ImportMap.Num() * sizeof(FObjectImport) / 1024,
                    Linker->ExportMap.Num(),
                    Linker->ExportMap.Num() * sizeof(FObjectExport) / 1024,
                    Linker->Generations.Num(), Linker->LazyLoaders.Num());
            }
            return 1;
        } else if (ParseCommand(&Str, L"ALL")) {
            TCHAR Filename[64];
            TCHAR Line[256];
            ANSICHAR AnsiLine[256];
            appSprintf(Filename, L"ObjAll.log");
            FArchive *File = GFileManager->CreateFileWriter(Filename);
            strcpy(AnsiLine, "List of all Objects :\r\n\r\n");
            WriteText(File, AnsiLine);
            appSprintf(Line, L"%40s - %80s\r\n", L"Class", L"Object");
            WriteText(File, appToAnsi(Line, AnsiLine));
            strcpy(AnsiLine, STAR_ROW);
            WriteText(File, AnsiLine);
            for (FObjectIterator It; It; ++It) {
                appSprintf(Line, L"%40s - %80s\r\n", It->GetClass()->GetName(),
                    It->GetPathName());
                WriteText(File, appToAnsi(Line, AnsiLine));
            }
            strcpy(AnsiLine, STAR_ROW);
            WriteText(File, AnsiLine);
            delete File;
            return 1;
        }
        return 0;
    } else if (ParseCommand(&Str, L"GTIME"))
        return 1;
    else
        return 0;
}
