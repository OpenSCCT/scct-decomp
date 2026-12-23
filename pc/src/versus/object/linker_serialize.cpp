// linker_serialize.cpp -- memory and reference walk of a package linker's tables
#include "linker_tables.h"
#include "../core/array_destroy.h"

// ULinker::Serialize
void ULinker::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar.CountBytes(ImportMap.ArrayNum * sizeof(FObjectImport),
                  ImportMap.ArrayMax * sizeof(FObjectImport));
    Ar.CountBytes(ExportMap.ArrayNum * sizeof(FObjectExport),
                  ExportMap.ArrayMax * sizeof(FObjectExport));
    Ar << NameMap << LinkerRoot;
    for (INT i = 0; i < ExportMap.Num(); i++)
        Ar << ExportMap(i).ObjectName;
    for (INT j = 0; j < ImportMap.Num(); j++) {
        FObjectImport &Import = ImportMap(j);
        Ar << (UObject *&)Import.SourceLinker;
        Ar << Import.ClassPackage << Import.ClassName;
    }
}
