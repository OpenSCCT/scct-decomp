// visitor.h -- the visitors of what a Magma menu file holds
//
// The slots are the retail ones. Accept of each class calls the method named after it.
#ifndef CAMPAIGN_MAGMA_VISITOR_H
#define CAMPAIGN_MAGMA_VISITOR_H

namespace magma {

class Visitor;

// The base of what a menu file holds: vtable at VA 0x110dad24.
class Object {
public:
    virtual ~Object() {}
    virtual void Accept(Visitor &visitor) = 0;
};

class Package;
class Text;
class Image;
class RectShape;
class List;
class EditBox;
class Placeholder;
class Slider;
class AreaInst;
class AutonomousAreaInst;
class ButtonInst;
class CheckBoxInst;
class RadioButtonInst;
class Area;
class Page;
class ButtonArea;
class CheckBoxArea;
class Cursor;
class Child;
class TimedKey;
class Keyframe;
class PositionKeyframe;
class RectKeyframe;
class TextKeyframe;
class ImageKeyframe;
class RectShapeKeyframe;
class Widget;
class CheckButton;
class RadioButton;
class AreaLink;
class Material;
class GotoFrameAction;
class ContinueAction;
class StopAction;
class PushPageAction;
class PopPageAction;
class ActionEventHandler;
class Font;
class PixmapFont;
class ExternalFont;
class Content;
class Action;

// Does nothing for every class: vtable at VA 0x1113aa00.
class Visitor {
public:
    virtual ~Visitor() {}
    virtual void VisitPackage(Package &) {}
    virtual void VisitText(Text &) {}
    virtual void VisitImage(Image &) {}
    virtual void VisitRectShape(RectShape &) {}
    virtual void VisitList(List &) {}
    virtual void VisitEditBox(EditBox &) {}
    virtual void VisitPlaceholder(Placeholder &) {}
    virtual void VisitSlider(Slider &) {}
    virtual void VisitAreaInst(AreaInst &) {}
    virtual void VisitAutonomousAreaInst(AutonomousAreaInst &) {}
    virtual void VisitButtonInst(ButtonInst &) {}
    virtual void VisitCheckBoxInst(CheckBoxInst &) {}
    virtual void VisitRadioButtonInst(RadioButtonInst &) {}
    virtual void VisitArea(Area &) {}
    virtual void VisitPage(Page &) {}
    virtual void VisitButtonArea(ButtonArea &) {}
    virtual void VisitCheckBoxArea(CheckBoxArea &) {}
    virtual void VisitCursor(Cursor &) {}
    virtual void VisitChild(Child &) {}
    virtual void VisitTimedKey(TimedKey &) {}
    virtual void VisitKeyframe(Keyframe &) {}
    virtual void VisitRectKeyframe(RectKeyframe &) {}
    virtual void VisitPositionKeyframe(PositionKeyframe &) {}
    virtual void VisitTextKeyframe(TextKeyframe &) {}
    virtual void VisitImageKeyframe(ImageKeyframe &) {}
    virtual void VisitRectShapeKeyframe(RectShapeKeyframe &) {}
    virtual void VisitWidget(Widget &) {}
    virtual void VisitCheckButton(CheckButton &) {}
    virtual void VisitRadioButton(RadioButton &) {}
    virtual void VisitAreaLink(AreaLink &) {}
    virtual void VisitMaterial(Material &) {}
    virtual void VisitGotoFrameAction(GotoFrameAction &) {}
    virtual void VisitContinueAction(ContinueAction &) {}
    virtual void VisitStopAction(StopAction &) {}
    virtual void VisitPushPageAction(PushPageAction &) {}
    virtual void VisitPopPageAction(PopPageAction &) {}
    virtual void VisitActionEventHandler(ActionEventHandler &) {}
    virtual void VisitFont(Font &) {}
    virtual void VisitPixmapFont(PixmapFont &) {}
    virtual void VisitExternalFont(ExternalFont &) {}
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_VISITOR_H
