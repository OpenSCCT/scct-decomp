// input.h -- UInput, what turns the keys and axes of a viewport into script variables and commands
#ifndef CAMPAIGN_INPUT_INPUT_H
#define CAMPAIGN_INPUT_INPUT_H

#include "../object/subsystem.h"

// Engine.Input: 0x107c bytes by its registration. Its own functions and members are not recovered yet.
class UInput : public USubsystem {
public:
    virtual ~UInput() { ConditionalDestroy(); }
};

#endif // CAMPAIGN_INPUT_INPUT_H
