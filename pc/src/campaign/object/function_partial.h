// function_partial.h -- an older partial view, which function.h replaces
// UFunction
#ifndef CAMPAIGN_OBJECT_FUNCTION_H
#define CAMPAIGN_OBJECT_FUNCTION_H

#include "field_partial.h"

#ifdef SCCT_VERSUS

// Core.Function: 0x7c bytes, 34 virtual functions
class UFunction : public UStruct {
public:
    virtual ~UFunction();

    BYTE unk_68[0x14];
};

#endif // SCCT_VERSUS

#endif // CAMPAIGN_OBJECT_FUNCTION_H
