// versus_mgm_text_keyframe.cpp -- constructor of the Magma text keyframe

#include "unreal_types.h"
#include "versus_mgm_key_states.h"

// MgmTextKeyframe::MgmTextKeyframe
MgmTextKeyframe::MgmTextKeyframe()
    : TextColor(0xffffffff), ShadowColor(0xffffffff), Height(10.0f), ShadowOffsetX(0),
      ShadowOffsetY(0), Leading(10), Tracking(0), OffsetY(0), ScrollOffset(0)
{
}
