// mopp_code_builder.h -- makes the program of a tree of boxes for a collection of shapes
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_MOPP_CODE_BUILDER_H
#define CAMPAIGN_LIB_HAVOK_MOPP_CODE_BUILDER_H

#include "mopp_code.h"

class hkShapeCollection;

// How close the boxes lie to the shapes and what a tree may cost.
class hkMoppSettings {
public:
    hkMoppSettings(); // 0x507c30
    virtual void unk_00();

    int unk_04[3];
    hkReal unk_10[4];
    hkReal unk_20;
    hkReal unk_24;
    hkReal unk_28;
    hkBool unk_2c;
    hkBool unk_2d;
};

hkMoppCode* hkBuildMoppCode(const hkShapeCollection* collection, const hkMoppSettings& settings); // 0x507a40

#endif // CAMPAIGN_LIB_HAVOK_MOPP_CODE_BUILDER_H
