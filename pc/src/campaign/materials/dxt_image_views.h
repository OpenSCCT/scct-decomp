// dxt_image_views.h -- FDXTImage as its user sees it
#ifndef CAMPAIGN_MATERIALS_DXT_IMAGE_VIEWS_H
#define CAMPAIGN_MATERIALS_DXT_IMAGE_VIEWS_H

#include "../../unreal_types.h"

// VIEW: the class of dxt_image.cpp, to be joined with that file. Its functions may not be seen here, retail calls them.
class FDXTImage {
public:
    FDXTImage();                    // 0x1aba30
    virtual ~FDXTImage();           // 0x1aba50

    void AllocatePixels();          // 0x1abb00, the name is invented
    void Decompress();              // 0x1abef0, the name is invented

    BYTE *Blocks;       // 0x4
    BYTE *Pixels;       // 0x8
    INT   Format;       // 0xc
    INT   Width;        // 0x10
    INT   Height;       // 0x14
};

#endif // CAMPAIGN_MATERIALS_DXT_IMAGE_VIEWS_H
