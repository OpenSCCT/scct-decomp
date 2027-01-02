// end_load.cpp -- the last steps when packages have been read
#include "../core/app_memory.h"
#include "../core/compiled_out_check.h"
#include "class.h"
#include "linker.h"
#include "object_flags.h"

// UObject::ConditionalPostLoad, in line here as well as a function of its own (0x3d7aa0)
// VIEW: part of UObject, to be joined with object.h
inline void UObject::ConditionalPostLoad()
{
    if (GetFlags() & RF_NeedPostLoad) {
        ClearFlags(RF_NeedPostLoad | RF_DebugPostLoad);
        PostLoad();
    }
}

// Puts one list of objects behind another. The name is invented.
inline void AppendObjects(TArray<UObject *> &List, const TArray<UObject *> &More)
{
    if (More.Num()) {
        check(More.Num() > 0);
        INT Count = More.Num();
        INT First = List.Add(More.Num());
        appMemcpy(&List(First), &More(0), Count * sizeof(UObject *));
    }
}

// UObject::EndLoad (0x3dbb10): the last one of nested calls reads the objects that are still missing, which may ask for
// more objects, and lets all of them finish. After that no import is bound to an object of a package any more.
void UObject::EndLoad()
{
    if (--GObjBeginLoadCount == 0) {
        TArray<UObject *> ObjLoaded = GObjLoaded;
        GObjLoaded.Empty();
        INT i;
        for (i = 0; i < ObjLoaded.Num(); i++) {
            UObject *Object = ObjLoaded(i);
            if (Object->GetFlags() & RF_NeedLoad) {
                Object->GetLinker()->Preload(Object);
                AppendObjects(ObjLoaded, GObjLoaded);
                GObjLoaded.Empty();
            }
        }
        for (i = 0; i < ObjLoaded.Num(); i++)
            ObjLoaded(i)->ConditionalPostLoad();
        ObjLoaded.Empty();
        if (GImportCount) {
            for (i = 0; i < GObjLoaders.Num(); i++) {
                for (INT j = 0; j < GObjLoaders(i)->ImportMap.Num(); j++) {
                    FObjectImport &Import = GObjLoaders(i)->ImportMap(j);
                    if (Import.XObject && !(Import.XObject->GetFlags() & RF_Native))
                        Import.XObject = 0;
                }
            }
        }
        GImportCount = 0;
    }
}
