// package.h -- UPackage, the outermost object of a package file
#ifndef VERSUS_OBJECT_PACKAGE_H
#define VERSUS_OBJECT_PACKAGE_H

#include "object.h"

class UPackage : public UObject {
public:
    INT   unk_28;
    DWORD PackageFlags;
    void *DllHandle;        // the program library with its native code, or 0

    UPackage();
    void *operator new(unsigned int, UObject *InOuter, FName InName, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, InOuter, InName, Flags);
    }

    static void InternalConstructor(void *Mem);

    virtual ~UPackage();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

#endif // VERSUS_OBJECT_PACKAGE_H
