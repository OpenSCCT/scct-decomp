// versus_mgm_drawables.h -- keyframes and the contents that draw them in the Magma library
#ifndef VERSUS_MGM_DRAWABLES_H
#define VERSUS_MGM_DRAWABLES_H

#include "versus_mgm_heap.h"
#include "versus_mgm_widgets.h"

// The library's heap.
inline void *operator new(unsigned int Bytes)
{
    return MagmaMalloc(Bytes, 0);
}

inline void operator delete(void *Pointer)
{
    MagmaFree(Pointer);
}

// The animated state every keyframe has: a rotation and a color.
class MgmStateKeyframe : public MgmKeyframe {
public:
    MgmStateKeyframe() : Rotation(0.0f), StateColor(0xffffffff) {}
    virtual ~MgmStateKeyframe() {}

    FLOAT Rotation;
    DWORD StateColor;
};

class MgmPositionKeyframe : public MgmStateKeyframe {
public:
    MgmPositionKeyframe() {}
    MgmPositionKeyframe(const MgmPoint &InPosition) : Position(InPosition) {}
    virtual ~MgmPositionKeyframe() {}

    MgmPoint Position;
};

class MgmRectKeyframe : public MgmStateKeyframe {
public:
    MgmImageRegion Region;
};

// The stack of positions pages draw with.
class MgmPositionStack {
public:
    void Combine(MgmPositionKeyframe &Result, const MgmPositionKeyframe &Offset);
    void Push(const MgmPositionKeyframe &Position);
    void Pop();
};

extern MgmPositionStack *GMgmPositionStack;

extern "C" unsigned char __cdecl is_ui_type(int Type);

#endif
