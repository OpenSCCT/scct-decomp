// function.h -- UFunction
#ifndef VERSUS_OBJECT_FUNCTION_H
#define VERSUS_OBJECT_FUNCTION_H

#include "field_unmerged.h"

// Core.Function: 0x7c bytes, 34 virtual functions
class UFunction : public UStruct {
public:
    virtual ~UFunction();

    BYTE unk_68[0x14];
};

#endif // VERSUS_UNREAL_FUNCTION_H
