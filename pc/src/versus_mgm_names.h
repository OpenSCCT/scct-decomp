// versus_mgm_names.h -- the name tables of the Magma library
#ifndef VERSUS_MGM_NAMES_H
#define VERSUS_MGM_NAMES_H

#include "unreal_types.h"

// The library's name tables, one for each kind of enumerated attribute.
enum EMgmNameTable {
    MGMNAMES_Area = 0,
    MGMNAMES_Interpolation = 1,
    MGMNAMES_Element = 2,
    MGMNAMES_Alignment = 3,
    MGMNAMES_Direction = 4,
    MGMNAMES_State = 5,
    MGMNAMES_ToggleState = 6,
    MGMNAMES_Action = 7,
    MGMNAMES_Font = 8,
    MGMNAMES_HeaderFooter = 9,
    MGMNAMES_Orientation = 10,
    MGMNAMES_Order = 11,
    MGMNAMES_Timing = 12,
    MGMNAMES_Blending = 13,
    MGMNAMES_Mask = 14,
    MGMNAMES_Format = 15,
    MGMNAMES_Handler = 16,
    MGMNAMES_Event = 17
};

// The tables and the number of names in each. The names are invented.
extern const char *GMgmNames[][30];
extern INT GMgmNameCounts[];

const char *GetMgmName(INT Table, INT Index);
INT FindMgmNameIndex(INT Table, const char *Name);

#endif
