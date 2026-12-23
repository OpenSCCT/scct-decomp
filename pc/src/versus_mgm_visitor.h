// versus_mgm_visitor.h -- the visitors of what a Magma menu file holds
//
// The slots are the retail ones. The class and method names are invented: each method is named
// for the class whose Accept calls it.
#ifndef VERSUS_MGM_VISITOR_H
#define VERSUS_MGM_VISITOR_H

#include "versus_mgm_geometry.h"

class MgmVisitor;

// The base of what a menu file holds: vtable at VA 0x10c03304. Accept takes a visitor to the
// method for the object's class.
class MgmInterface {
public:
    virtual ~MgmInterface() {}
    virtual void Accept(MgmVisitor &Visitor) = 0;
};

class MgmPackage;
class MgmText;
class MgmImage;
class MgmList;
class MgmTextEntry;
class MgmRectContent;
class MgmSlider;
class MgmAreaContent;
class MgmButtonContent;
class MgmCheckBoxContent;
class MgmRadioButtonContent;
class MgmArea;
class MgmPage;
class MgmStateArea;
class MgmToggleArea;
class MgmCursor;
class MgmChild;
class MgmTimedKey;
class MgmKeyframe;
class MgmRectKeyframe;
class MgmPositionKeyframe;
class MgmTextKeyframe;
class MgmImageKeyframe;
class MgmWidget;
class MgmCheckButton;
class MgmRadioButton;
class MgmAreaLink;
class MgmMaterial;
class MgmFrameAction;
class MgmContinueAction;
class MgmStopAction;
class MgmPushPageAction;
class MgmPopPageAction;
class MgmSoundAction;
class MgmActionHandler;
class MgmFontBase;
class MgmFont;
class MgmExternalFont;
class MgmContent;
class MgmAction;
class MgmTextObserver;

// Does nothing for every class: vtable at VA 0x10be0b98.
class MgmVisitor {
public:
    virtual ~MgmVisitor() {}
    virtual void VisitPackage(MgmPackage &) {}
    virtual void VisitText(MgmText &) {}
    virtual void VisitImage(MgmImage &) {}
    virtual void VisitList(MgmList &) {}
    virtual void VisitTextEntry(MgmTextEntry &) {}
    virtual void VisitRectContent(MgmRectContent &) {}
    virtual void VisitSlider(MgmSlider &) {}
    virtual void VisitAreaContent(MgmAreaContent &) {}
    virtual void VisitButtonContent(MgmButtonContent &) {}
    virtual void VisitCheckBoxContent(MgmCheckBoxContent &) {}
    virtual void VisitRadioButtonContent(MgmRadioButtonContent &) {}
    virtual void VisitArea(MgmArea &) {}
    virtual void VisitPage(MgmPage &) {}
    virtual void VisitStateArea(MgmStateArea &) {}
    virtual void VisitToggleArea(MgmToggleArea &) {}
    virtual void VisitCursor(MgmCursor &) {}
    virtual void VisitChild(MgmChild &) {}
    virtual void VisitTimedKey(MgmTimedKey &) {}
    virtual void VisitKeyframe(MgmKeyframe &) {}
    virtual void VisitRectKeyframe(MgmRectKeyframe &) {}
    virtual void VisitPositionKeyframe(MgmPositionKeyframe &) {}
    virtual void VisitTextKeyframe(MgmTextKeyframe &) {}
    virtual void VisitImageKeyframe(MgmImageKeyframe &) {}
    virtual void VisitWidget(MgmWidget &) {}
    virtual void VisitCheckButton(MgmCheckButton &) {}
    virtual void VisitRadioButton(MgmRadioButton &) {}
    virtual void VisitAreaLink(MgmAreaLink &) {}
    virtual void VisitMaterial(MgmMaterial &) {}
    virtual void VisitFrameAction(MgmFrameAction &) {}
    virtual void VisitContinueAction(MgmContinueAction &) {}
    virtual void VisitStopAction(MgmStopAction &) {}
    virtual void VisitPushPageAction(MgmPushPageAction &) {}
    virtual void VisitPopPageAction(MgmPopPageAction &) {}
    virtual void VisitSoundAction(MgmSoundAction &) {}
    virtual void VisitActionHandler(MgmActionHandler &) {}
    virtual void VisitFontBase(MgmFontBase &) {}
    virtual void VisitFont(MgmFont &) {}
    virtual void VisitExternalFont(MgmExternalFont &) {}
};

// Goes through what an object owns. A class without a step of its own takes the step of the class
// it derives from.
class MgmDefaultVisitor : public MgmVisitor {
public:
    virtual void VisitPackage(MgmPackage &Package);
    virtual void VisitButtonContent(MgmButtonContent &Content)
    {
        VisitAreaContent((MgmAreaContent &)Content);
    }
    virtual void VisitCheckBoxContent(MgmCheckBoxContent &Content)
    {
        VisitButtonContent((MgmButtonContent &)Content);
    }
    virtual void VisitRadioButtonContent(MgmRadioButtonContent &Content)
    {
        VisitCheckBoxContent((MgmCheckBoxContent &)Content);
    }
    virtual void VisitArea(MgmArea &Area);
    virtual void VisitPage(MgmPage &Page);
    virtual void VisitStateArea(MgmStateArea &Area);
    virtual void VisitToggleArea(MgmToggleArea &Area);
    virtual void VisitCursor(MgmCursor &Cursor);
    virtual void VisitChild(MgmChild &Child);
    virtual void VisitWidget(MgmWidget &Widget);
    virtual void VisitCheckButton(MgmCheckButton &Button);
    virtual void VisitRadioButton(MgmRadioButton &Button);
};

#endif
