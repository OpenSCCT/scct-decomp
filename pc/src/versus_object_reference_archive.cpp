// versus_object_reference_archive.cpp -- finding the shortest chain of references to each object
#include "versus_object_archives.h"

// FReferenceArchive::operator<<
FArchive &FReferenceArchive::operator<<(UObject *&InObject)
{
    UObject *Object = InObject;
    if (Object) {
        FReferenceStep *Known = Map->Find(Object);
        if (!Known || Depth < Known->Depth)
            Map->Set(Object, FReferenceStep(Depth, Referencer));
        if (Object->GetFlags() & RF_Unvisited) {
            Object->ClearFlags(RF_Unvisited);
            UObject *OldReferencer = Referencer;
            Referencer = Object;
            Depth++;
            Object->Serialize(*this);
            Depth--;
            Referencer = OldReferencer;
        }
    }
    return *this;
}
