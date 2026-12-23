// versus_mgm_inlines.h -- members of the Magma types that some sources expand and others call
//
// A source that expands them includes this header. The copy that versus_mgm_keyframes.cpp calls
// of Translate is the function at 0x29ffc0 and the copy of GetId is at 0x2a5090.
#ifndef VERSUS_MGM_INLINES_H
#define VERSUS_MGM_INLINES_H

#include "versus_mgm_children.h"

inline void MgmImageRegion::Translate(INT DeltaX, INT DeltaY)
{
    Left += DeltaX;
    Right += DeltaX;
    Top += DeltaY;
    Bottom += DeltaY;
}

inline void MgmArea::SetFrame(INT Frame, bool bUpdate)
{
    SetTime(MillisecondsPerFrame * Frame * 0.001f, bUpdate);
}

// Always called: the destructor of the ID it gives keeps the compiler from expanding it.
inline MgmId MgmChild::GetId() const
{
    return Id;
}

#endif
