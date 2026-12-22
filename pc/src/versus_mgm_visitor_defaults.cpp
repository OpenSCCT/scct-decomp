// versus_mgm_visitor_defaults.cpp -- how a Magma visitor treats the derived kinds of areas and
// elements, and what the page visitor restores in texts and lists
//
// The slots are the retail ones; they agree with those of MgmFileReader, which are named for
// the class each method reads. The class and method names are invented.

class MgmFile;
class MgmImage;
class MgmTextEntry;
class MgmSlider;
class MgmAreaContent;

class MgmArea {
};

class MgmPage : public MgmArea {
};

class MgmStateArea : public MgmArea {
};

class MgmToggleArea : public MgmStateArea {
};

class MgmCursor : public MgmArea {
};

class MgmChild {
};

class MgmWidget : public MgmChild {
};

class MgmTimedKey;
class MgmKeyframe;
class MgmRectKeyframe;
class MgmPositionKeyframe;
class MgmTextKeyframe;
class MgmImageKeyframe;

class MgmText {
public:
    // Drops the text unless a name in the menu file gave it. At 0x2b5ed0.
    void ClearText();
};

class MgmList {
public:
    void Clear();
};

// Visits the objects of a menu file by kind. A kind without a step of its own takes the step of
// the class it derives from.
class MgmVisitor {
public:
    virtual ~MgmVisitor();
    virtual void VisitFile(MgmFile *File);
    virtual void VisitText(MgmText *Text);
    virtual void VisitImage(MgmImage *Image);
    virtual void VisitList(MgmList *List);
    virtual void VisitTextEntry(MgmTextEntry *Entry);
    virtual void VisitorSlot6();
    virtual void VisitSlider(MgmSlider *Slider);
    virtual void VisitAreaContent(MgmAreaContent *Content);
    virtual void VisitorSlot9();
    virtual void VisitorSlot10();
    virtual void VisitorSlot11();
    virtual void VisitArea(MgmArea *Area);
    virtual void VisitPage(MgmPage *Page);
    virtual void VisitStateArea(MgmStateArea *Area);
    virtual void VisitToggleArea(MgmToggleArea *Area);
    virtual void VisitCursor(MgmCursor *Cursor);
    virtual void VisitChild(MgmChild *Child);
    virtual void VisitTimedKey(MgmTimedKey *Key);
    virtual void VisitKeyframe(MgmKeyframe *Keyframe);
    virtual void VisitRectKeyframe(MgmRectKeyframe *Keyframe);
    virtual void VisitPositionKeyframe(MgmPositionKeyframe *Keyframe);
    virtual void VisitTextKeyframe(MgmTextKeyframe *Keyframe);
    virtual void VisitImageKeyframe(MgmImageKeyframe *Keyframe);
    virtual void VisitWidget(MgmWidget *Widget);
};

// Restores what the pages of a file show.
class MgmPageVisitor : public MgmVisitor {
public:
    virtual void VisitText(MgmText *Text);
    virtual void VisitList(MgmList *List);
};

// MgmVisitor::VisitToggleArea
void MgmVisitor::VisitToggleArea(MgmToggleArea *Area)
{
    VisitStateArea(Area);
}

// MgmVisitor::VisitPage: retail keeps one copy for this, VisitStateArea and VisitCursor.
void MgmVisitor::VisitPage(MgmPage *Page)
{
    VisitArea(Page);
}

// MgmVisitor::VisitWidget
void MgmVisitor::VisitWidget(MgmWidget *Widget)
{
    VisitChild(Widget);
}

// MgmPageVisitor::VisitText
void MgmPageVisitor::VisitText(MgmText *Text)
{
    Text->ClearText();
}

// MgmPageVisitor::VisitList
void MgmPageVisitor::VisitList(MgmList *List)
{
    List->Clear();
}
