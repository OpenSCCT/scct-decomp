// versus_object_resolve_name.cpp -- resolving a package and group given as registered names
//
// Versus adds a form of UObject::ResolveName that takes names instead of text (retail 0x1aaa0).

#include "versus_core_objects.h"

// UObject::ResolveName, by registered names
UBOOL UObject::ResolveName(UObject *&InPackage, FName PackageName, FName GroupName, UBOOL Create,
                           UBOOL Throw)
{
    if (PackageName != NAME_None) {
        if (Create) {
            InPackage = CreatePackage(InPackage, NAME_None, NAME_None, PackageName);
            if (GroupName != NAME_None)
                InPackage = CreatePackage(InPackage, NAME_None, NAME_None, GroupName);
        } else {
            UObject *Found = FindObject<UPackage>(InPackage, NAME_None, NAME_None, PackageName);
            if (!Found) {
                Found = FindObject<UObject>(InPackage, NAME_None, NAME_None, PackageName);
                if (!Found)
                    return 0;
            }
            InPackage = Found;
            if (GroupName != NAME_None) {
                Found = FindObject<UPackage>(Found, NAME_None, NAME_None, GroupName);
                if (!Found) {
                    Found = FindObject<UObject>(InPackage, NAME_None, NAME_None, GroupName);
                    if (!Found)
                        return 0;
                }
            }
            InPackage = Found;
        }
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ResolveName(UObject *O, FName A, FName B)
{
    UBOOL (*Resolve)(UObject *&, FName, FName, UBOOL, UBOOL) = &UObject::ResolveName;
    Escape((void *)Resolve);
    Escape(FindObject<UObject>(O, A, B, A, 1));
}
