// sgad_sticky_cam.h -- SGadStickyCam as the Versus executable builds it
#ifndef VERSUS_GAME_GADGETS_SGAD_STICKY_CAM_H
#define VERSUS_GAME_GADGETS_SGAD_STICKY_CAM_H

#include "../../build.h"
#include "../sbase_classes.h"
#include "../objects/szone_tips.h"
#include "../../core/string_no_init.h"

// SGadStickyCam: 0x38c bytes. Its destructor destroys an array of three strings; what
// they hold is not recovered.
class ASGadStickyCam : public ASGadget {
public:
    virtual ~ASGadStickyCam();

    BYTE          unk_350[0x8];
    FStringNoInit unk_358[3];
    BYTE          unk_37c[0x10];
};

#endif
