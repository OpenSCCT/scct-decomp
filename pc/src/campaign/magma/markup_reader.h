// markup_reader.h -- reads a package from its markup file
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_MARKUP_READER_H
#define CAMPAIGN_MAGMA_MARKUP_READER_H

#include "edit_box.h"
#include "factories.h"
#include "instances.h"
#include "list_content.h"
#include "markup.h"
#include "package.h"
#include "slider_content.h"

namespace magma {

// Fills a package and its objects from the elements of a document. Vtable at VA 0x1113ad70.
class MarkupReader : public Visitor {
public:
    DECLARE_MAGMA_ALLOCATION

    MarkupReader(Package *inPackage, const char *inDirectory, const PackageList &inPackages);
    virtual ~MarkupReader() {}
    virtual void VisitPackage(Package &inPackage);
    virtual void VisitText(Text &text);
    virtual void VisitImage(Image &image);
    virtual void VisitRectShape(RectShape &shape);
    virtual void VisitList(List &list);
    virtual void VisitEditBox(EditBox &editBox);
    virtual void VisitSlider(Slider &slider);
    virtual void VisitAreaInst(AreaInst &instance);
    virtual void VisitAutonomousAreaInst(AutonomousAreaInst &instance);
    virtual void VisitButtonInst(ButtonInst &instance);
    virtual void VisitCheckBoxInst(CheckBoxInst &instance);
    virtual void VisitRadioButtonInst(RadioButtonInst &instance);
    virtual void VisitArea(Area &area);
    virtual void VisitPage(Page &page);
    virtual void VisitButtonArea(ButtonArea &area);
    virtual void VisitCheckBoxArea(CheckBoxArea &area);
    virtual void VisitCursor(Cursor &cursor);
    virtual void VisitChild(Child &child);
    virtual void VisitTimedKey(TimedKey &key);
    virtual void VisitKeyframe(Keyframe &keyframe);
    virtual void VisitRectKeyframe(RectKeyframe &keyframe);
    virtual void VisitPositionKeyframe(PositionKeyframe &keyframe);
    virtual void VisitTextKeyframe(TextKeyframe &keyframe);
    virtual void VisitImageKeyframe(ImageKeyframe &keyframe);
    virtual void VisitRectShapeKeyframe(RectShapeKeyframe &keyframe);
    virtual void VisitWidget(Widget &widget);
    virtual void VisitCheckButton(CheckButton &button);
    virtual void VisitRadioButton(RadioButton &button);
    virtual void VisitAreaLink(AreaLink &link);
    virtual void VisitMaterial(Material &material);
    virtual void VisitGotoFrameAction(GotoFrameAction &action);
    virtual void VisitContinueAction(ContinueAction &action);
    virtual void VisitStopAction(StopAction &action);
    virtual void VisitPushPageAction(PushPageAction &action);
    virtual void VisitPopPageAction(PopPageAction &action);
    virtual void VisitActionEventHandler(ActionEventHandler &handler);
    virtual void VisitExternalFont(ExternalFont &font);

    virtual bool Load(const char *fileName);
    Package *GetPackage() const;
    int GetErrorCount() const { return errorCount; }
    void AddError();
    const String &GetErrorText() const { return errorText; }
    void SetErrorText(const String &value);

protected:
    CMarkup document;
    // The area a program for making menus had open last.
    Area *lastActiveArea;
    Package *package;
    float version;
    String directory;
    const PackageList &packages;
    int errorCount;
    String errorText;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_MARKUP_READER_H
