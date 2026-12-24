// projector_info.h -- UProjectorRenderInfo, what the renderer keeps of a projector
#ifndef CAMPAIGN_RENDER_PROJECTOR_INFO_H
#define CAMPAIGN_RENDER_PROJECTOR_INFO_H

#include "../object/object.h"

// Engine.ProjectorRenderInfo: 0x10c bytes, 24 virtual functions (table at 0x110c1960)
class UProjectorRenderInfo : public UObject {
public:
    INT  RefCount;                  // 0x28, how many lists hold it; name invented
    BYTE unk_2c[0x10c - 0x2c];      // not recovered yet

    DECLARE_LAZY_CLASS_IN(UProjectorRenderInfo, L"Engine")
};

#endif // CAMPAIGN_RENDER_PROJECTOR_INFO_H
