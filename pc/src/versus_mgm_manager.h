#ifndef VERSUS_MGM_MANAGER_H
#define VERSUS_MGM_MANAGER_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_mgm_page_stack.h"
#include <list>

// An object the manager owns: it is deleted through its first virtual function.
class MgmManagedObject {
public:
    virtual ~MgmManagedObject();
};

// The base of FMagmaManager: the list of loaded objects, the page stack and the canvas size.
class FMagmaManagerBase {
public:
    FMagmaManagerBase();
    virtual ~FMagmaManagerBase();
    virtual void AddObject(MgmManagedObject *Object);
    virtual void DestroyObject(MgmManagedObject *&Object);

    std::list<MgmManagedObject *> Objects;
    MgmPageStack Pages;
    INT CanvasWidth;
    INT CanvasHeight;
};

#endif
