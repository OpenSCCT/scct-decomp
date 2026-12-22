#ifndef VERSUS_MGM_AREA_LINK_H
#define VERSUS_MGM_AREA_LINK_H

#include "versus_magma_library.h"
#include "versus_mgm.h"

// A name with the ID MgmNameId makes of it. Class and member names are invented.
class MgmResourceName {
public:
    MgmResourceName();

    void SetId(MgmId InId);
    void SetName(const ANSICHAR *InName);

    MgmId Id;
    MagmaString Name;
};

class MgmLinkBase {
public:
    virtual ~MgmLinkBase() {}
};

struct MgmTiming;
struct MgmFile;

// A content's reference to an area of a layout file, with the name it was found by.
class MgmAreaLink : public MgmLinkBase {
public:
    MgmAreaLink();
    virtual ~MgmAreaLink();

    void SetTiming(INT Index);

    MgmTiming *Timing;
    MgmArea *Area;
    MgmFile *File;
    MgmResourceName *Name;
};

#endif
