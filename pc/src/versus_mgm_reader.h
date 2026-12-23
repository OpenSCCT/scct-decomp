// versus_mgm_reader.h -- the reader of .mgm menu files
//
// The attribute names are the ones the reader looks for. Class and member names are invented.
#ifndef VERSUS_MGM_READER_H
#define VERSUS_MGM_READER_H

#include "versus_mgm_factory.h"
#include "versus_markup.h"
#include <string.h>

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

const char *GetMgmName(INT Table, INT Index);
INT FindMgmNameIndex(INT Table, const char *Name);

MagmaWideString MgmWiden(const char *Text);

void LinkNeighbors(MgmPage *Page);

// Four byte-sized color parts in one word. A file gives the lowest one first.
inline DWORD MgmColor(INT Fourth, INT Third, INT Second, INT First)
{
    return ((Fourth << 8 | Third) << 8 | Second) << 8 | First;
}

// Fills a package and its objects from their document. 0xa8 bytes; vtable at VA 0x10bf1730.
class MgmFileReader : public MgmPackageReader {
public:
    MgmFileReader(MgmPackage *InPackage, const char *InDirectory, MgmPackageList &InPackages);
    virtual ~MgmFileReader();
    virtual void VisitPackage(MgmPackage &InPackage);
    virtual void VisitText(MgmText &Text);
    virtual void VisitImage(MgmImage &Image);
    virtual void VisitList(MgmList &List);
    virtual void VisitTextEntry(MgmTextEntry &Entry);
    virtual void VisitSlider(MgmSlider &Slider);
    virtual void VisitAreaContent(MgmAreaContent &Content);
    virtual void VisitArea(MgmArea &InArea);
    virtual void VisitPage(MgmPage &Page);
    virtual void VisitStateArea(MgmStateArea &InArea);
    virtual void VisitToggleArea(MgmToggleArea &InArea);
    virtual void VisitCursor(MgmCursor &Cursor);
    virtual void VisitChild(MgmChild &InChild);
    virtual void VisitTimedKey(MgmTimedKey &Key);
    virtual void VisitKeyframe(MgmKeyframe &Keyframe);
    virtual void VisitRectKeyframe(MgmRectKeyframe &Keyframe);
    virtual void VisitPositionKeyframe(MgmPositionKeyframe &Keyframe);
    virtual void VisitTextKeyframe(MgmTextKeyframe &Keyframe);
    virtual void VisitImageKeyframe(MgmImageKeyframe &Keyframe);
    virtual void VisitWidget(MgmWidget &Widget);
    virtual void VisitCheckButton(MgmCheckButton &Button);
    virtual void VisitAreaLink(MgmAreaLink &Link);
    virtual void VisitMaterial(MgmMaterial &Material);
    virtual void VisitFrameAction(MgmFrameAction &Action);
    virtual void VisitContinueAction(MgmContinueAction &Action);
    virtual void VisitStopAction(MgmStopAction &Action);
    virtual void VisitPushPageAction(MgmPushPageAction &Action);
    virtual void VisitPopPageAction(MgmPopPageAction &Action);
    virtual void VisitSoundAction(MgmSoundAction &Action);
    virtual void VisitActionHandler(MgmActionHandler &Handler);
    virtual void VisitExternalFont(MgmExternalFont &Font);
    virtual bool Load(const char *FileName);

private:
    CMarkup Document;
    MgmArea *LastActiveArea;
    MgmPackage *Package;
    FLOAT Version;
    MagmaString Directory;
    MgmPackageList &Packages;
    INT NumErrors;
    MgmArea *Area;
    MgmChild *Child;
};

#endif
