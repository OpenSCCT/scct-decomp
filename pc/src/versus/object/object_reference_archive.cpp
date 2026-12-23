// object_reference_archive.cpp -- finding the shortest chain of references to each object
#include "object_archives.h"
#include "object_flags.h"

// FReferenceArchive::operator<<
FArchive &FReferenceArchive::operator<<(UObject *&InObject)
{
    UObject *Object = InObject;
    if (Object) {
        FReferenceStep *Known = Map->Find(Object);
        if (!Known || Depth < Known->Depth)
            Map->Set(Object, FReferenceStep(Depth, Referencer));
        if (Object->GetFlags() & RF_TagExp) {
            Object->ClearFlags(RF_TagExp);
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
