// linker_create_export.cpp -- ULinkerLoad::CreateExport, apart from linker.cpp: it calls IndexToObject, which
// the compiler would put in line if it saw the body
#include "class.h"
#include "linker.h"

// ULinkerLoad::CreateExport: the object of an export, created on the first call if it is meant for what runs
// here. Its contents are read later.
UObject *ULinkerLoad::CreateExport(INT Index)
{
    FObjectExport &Export = ExportMap(Index);
    if (!Export.Object && (Export.ObjectFlags & ContextFlags)) {
        UClass *LoadClass = (UClass *)IndexToObject(Export.ClassIndex);
        if (!LoadClass)
            LoadClass = UClass::StaticClass();
        if (LoadClass->GetFName() == NAME_Camera || LoadClass->GetFName() == NAME_PlayerInput)
            return 0;
        Preload(LoadClass);
        UObject *ThisParent = Export.PackageIndex ? IndexToObject(Export.PackageIndex) : LinkerRoot;
        if (Export.Object)
            return Export.Object;
        Export.Object = StaticConstructObject(LoadClass, ThisParent, Export.ObjectName,
                                              (Export.ObjectFlags & RF_Load) | RF_NeedLoad | RF_NeedPostLoad);
        Export.Object->SetLinker(this, Index);
        GObjLoaded.AddItem(Export.Object);
        if (Export.Object->IsA(UStruct::StaticClass()) && Export.SuperIndex)
            ((UStruct *)Export.Object)->SuperField = (UField *)IndexToObject(Export.SuperIndex);
        if (Export.Object->IsA(UClass::StaticClass()))
            ((UClass *)Export.Object)->Bind();
    }
    return Export.Object;
}
