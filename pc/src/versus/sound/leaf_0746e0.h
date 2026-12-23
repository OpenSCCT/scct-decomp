// leaf_0746e0.h -- types and the class object for the function at VA 0x109746e0.
// The class object at VA 0x10cc3638 is named by its address only. Its own unit is not identified.

#ifndef VERSUS_SOUND_LEAF_0746E0_H
#define VERSUS_SOUND_LEAF_0746E0_H

struct UnkType_746e0_Class
{
    unsigned char unk_00[0x28];
    UnkType_746e0_Class *unk_28;
};

struct UnkType_746e0_Object
{
    unsigned char unk_00[0x24];
    UnkType_746e0_Class *unk_24;
};

extern UnkType_746e0_Class Unk_10cc3638;

#endif
