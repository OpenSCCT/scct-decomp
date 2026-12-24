// palette_entry.h -- the palette entry of Windows
#ifndef CAMPAIGN_LIB_WIN32_PALETTE_ENTRY_H
#define CAMPAIGN_LIB_WIN32_PALETTE_ENTRY_H

#include "../../core/windows_types.h"

struct PALETTEENTRY {
    BYTE peRed;
    BYTE peGreen;
    BYTE peBlue;
    BYTE peFlags;
};

#endif
