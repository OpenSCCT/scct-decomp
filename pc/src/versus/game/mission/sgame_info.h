// sgame_info.h -- SGameInfo as the Versus executable builds it
#ifndef VERSUS_GAME_MISSION_SGAME_INFO_H
#define VERSUS_GAME_MISSION_SGAME_INFO_H

#include "../../build.h"
#include "../../engine/engine_classes.h"

// The class SGameInfo extends. Its name is not recovered: UnnamedInfo_ade10 is the placeholder
// unit versus-vd-ade10 gives the class of the destructor at RVA 0xade10. Its size is not
// established and its members are not declared here; the first member SGameInfo's own
// destructor destroys is at 0x4b4.
class UnnamedInfo_ade10 : public AInfo {
public:
    virtual ~UnnamedInfo_ade10();

    BYTE unk_2f8[0x4b4 - 0x2f8];
};

// SGameInfo: 0x4d4 bytes. Its destructor destroys one string; what it holds is not recovered.
class ASGameInfo : public UnnamedInfo_ade10 {
public:
    virtual ~ASGameInfo();

    FString unk_4b4;
    BYTE    unk_4c0[0x14];
};

#endif
