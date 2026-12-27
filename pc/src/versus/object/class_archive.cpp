// class_archive.cpp -- the serializer of a label in the code of a script state
#include "../core/archive.h"
#include "../core/name.h"

// A label and the place in the code it stands for.
struct FLabelEntry {
    FName Name;
    INT CodeOffset;
};

__declspec(noinline) FArchive &operator<<(FArchive &Ar, FLabelEntry &Label)
{
    Ar << Label.Name;
    Ar << Label.CodeOffset;
    return Ar;
}

// Scaffolding for the link, not part of the unit.
void Driver_SerializeLabels(FArchive *Ar, FLabelEntry *Labels, INT Count)
{
    for (INT i = 0; i < Count; i++)
        *Ar << Labels[i];
}
