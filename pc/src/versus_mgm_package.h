// versus_mgm_package.h -- a loaded Magma menu file and what it owns
#ifndef VERSUS_MGM_PACKAGE_H
#define VERSUS_MGM_PACKAGE_H

#include "versus_mgm_heap.h"
#include "versus_mgm_widgets.h"
#include <list>
#include <algorithm>
#include <string.h>

// A material of the package, told when the package's texture set changes.
class MgmMaterial {
public:
    virtual ~MgmMaterial();
    virtual void MaterialSlot1();
    virtual void MaterialSlot2();
    virtual void ChangeSet(INT NewSet, INT OldSet);
};

// A counted resource with a name.
class MgmResource {
public:
    virtual ~MgmResource();

    void Release();

    DWORD References;
    char Name[1];
};

// A holder of a counted resource.
class MgmResourceReference {
public:
    MgmResourceReference(const MgmResourceReference &Other);
    ~MgmResourceReference()
    {
        if (Object)
            Object->Release();
    }

    MgmResourceReference &operator=(const MgmResourceReference &Other);

    MgmResource *Object;
};

class MgmObject {
public:
    virtual ~MgmObject();
};

typedef std::map<MagmaString, MgmObject *, std::less<MagmaString>,
    MagmaAllocator<std::pair<const MagmaString, MgmObject *> > > MgmObjectMap;
typedef std::vector<MgmMaterial *, MagmaAllocator<MgmMaterial *> > MgmMaterialVector;
typedef std::vector<MgmResourceReference, MagmaAllocator<MgmResourceReference> > MgmResourceVector;

// 0x64 bytes; vtable at VA 0x10bf0f48.
class MgmPackage : public MgmInterface {
public:
    MgmPackage(const MagmaString &InFileName);
    virtual ~MgmPackage();

    void ChangeSet(INT NewSet);
    MgmObject *FindObject(const char *Name);
    void *FindResource(const char *Name);
    void AddObject(const char *Name, MgmObject *Object);

    std::vector<MgmInterface *, MagmaAllocator<MgmInterface *> > Areas;
    MgmMaterialVector Materials;
    MgmResourceVector Resources;
    MgmObjectMap Objects;
    MagmaString FileName;
    INT Set;
    short Width, Height;
};

class MgmResourceCache {
public:
    void RemoveUnused();
};

MgmResourceCache *GetMagmaResourceManager();

#endif
