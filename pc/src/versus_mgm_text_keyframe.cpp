// versus_mgm_text_keyframe.cpp -- constructor of the Magma text keyframe

#include "unreal_types.h"

struct MgmImageRegion {
    short Left, Right, Top, Bottom;
    MgmImageRegion() : Left(0), Right(20), Top(20), Bottom(0) {}
};

// MGM serializes ROTATION and STATECOLOR for every keyframe.
class MgmKeyframe {
public:
    MgmKeyframe() : Rotation(0.0f), StateColor(0xffffffff) {}
    virtual ~MgmKeyframe();

    FLOAT Rotation;
    DWORD StateColor;
};

class MgmRectKeyframe : public MgmKeyframe {
public:
    MgmRectKeyframe() {}
    virtual ~MgmRectKeyframe();

    MgmImageRegion Region;
};

// Vtable at VA 0x10bf150c.
class MgmTextKeyframe_2ab090 : public MgmRectKeyframe {
public:
    MgmTextKeyframe_2ab090();
    virtual ~MgmTextKeyframe_2ab090();

private:
    DWORD unk_14;
    DWORD unk_18;
    FLOAT unk_1c;
    BYTE unk_20;
    BYTE unk_21;
    INT unk_24;
    DWORD unk_28;
    DWORD unk_2c;
    DWORD unk_30;
};

// MgmTextKeyframe_2ab090::MgmTextKeyframe_2ab090
MgmTextKeyframe_2ab090::MgmTextKeyframe_2ab090()
    : unk_14(0xffffffff), unk_18(0xffffffff), unk_1c(10.0f), unk_20(0), unk_21(0), unk_24(10),
      unk_28(0), unk_2c(0), unk_30(0)
{
}
