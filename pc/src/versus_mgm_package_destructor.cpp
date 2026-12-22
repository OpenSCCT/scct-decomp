// versus_mgm_package_destructor.cpp -- releases a loaded Magma menu file

#include "versus_mgm_heap.h"
#include "versus_mgm_widgets.h"

// The classes of versus_mgm_package.h, with two more facts the destructor shows: the reference's
// release is inline, and the list of resources is a class of its own around the vector.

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

    void Release()
    {
        if (References <= 1)
            delete this;
        else
            References--;
    }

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

// The resources a package holds.
class MgmResourceList
    : public std::vector<MgmResourceReference, MagmaAllocator<MgmResourceReference> > {};

// 0x64 bytes; vtable at VA 0x10bf0f48.
class MgmPackage : public MgmInterface {
public:
    MgmPackage(const MagmaString &InFileName);
    virtual ~MgmPackage();

    std::vector<MgmInterface *, MagmaAllocator<MgmInterface *> > Areas;
    MgmMaterialVector Materials;
    MgmResourceList Resources;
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

// MgmPackage::~MgmPackage
MgmPackage::~MgmPackage()
{
    INT i;
    for (i = 0; i < Areas.size(); i++)
        delete Areas[i];
    Areas.clear();
    for (i = 0; i < Materials.size(); i++)
        delete Materials[i];
    Materials.clear();
    Resources.clear();
    GetMagmaResourceManager()->RemoveUnused();
    for (MgmObjectMap::iterator It = Objects.begin(); It != Objects.end(); ++It)
        delete It->second;
    Objects.clear();
}
