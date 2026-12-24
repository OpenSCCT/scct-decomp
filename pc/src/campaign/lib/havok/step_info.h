// step_info.h -- the time of one step of the world
//
// The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_STEP_INFO_H
#define CAMPAIGN_LIB_HAVOK_STEP_INFO_H

#include "havok_base.h"

struct hkStepInfo {
    hkReal m_deltaTime;
    hkReal m_invDeltaTime;
    int unk_08[2];
};

#endif // CAMPAIGN_LIB_HAVOK_STEP_INFO_H
