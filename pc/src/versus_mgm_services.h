#ifndef VERSUS_MGM_SERVICES_H
#define VERSUS_MGM_SERVICES_H

#include "versus_build.h"
#include "unreal_types.h"

// The parts of the MGM (Magma) library are reached through one global pointer each. The manager
// creates and destroys them. Class and function names are invented unless a comment says more.

// Three owned objects, destroyed in order.
class MgmHandlerSet {
public:
    MgmHandlerSet();
    ~MgmHandlerSet();

private:
    DWORD unk_00[3];
};

class MgmRenderState;

extern MgmHandlerSet *GMgmHandlerSet;
extern MgmRenderState *GMgmRenderState;

void CreateMgmHandlerSet();
void CreateMgmRenderState();
void DestroyMgmRenderState();

inline void DestroyMgmHandlerSet()
{
    delete GMgmHandlerSet;
    GMgmHandlerSet = 0;
}

#endif
