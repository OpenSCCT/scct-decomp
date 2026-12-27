// contents.h -- what the children of an area show
//
// The content types and the events have the names of the library's own name tables. Other names are
// invented.
#ifndef CAMPAIGN_MAGMA_CONTENTS_H
#define CAMPAIGN_MAGMA_CONTENTS_H

#include "areas.h"
#include "handlers.h"
#include "keyframes.h"

namespace magma {

// What GetType gives: an index into the library's name table of elements.
enum ContentType {
    CONTENT_AreaInst,
    CONTENT_AutonomousAreaInst,
    CONTENT_ButtonInst,
    CONTENT_CheckBoxInst,
    CONTENT_RadioButtonInst,
    CONTENT_Image,
    CONTENT_RectShape,
    CONTENT_Movie,
    CONTENT_Text,
    CONTENT_EditBox,
    CONTENT_List,
    CONTENT_Placeholder,
    CONTENT_Slider
};

// Whether a type of content fills the rectangle of its own keyframe.
bool HasRectKeyframe(int type);

// What a child shows. The keyframe is a member of the class that derives from this one.
class Content : public Object {
public:
    Content(Keyframe *inKeyframe) : keyframe(inKeyframe) {}
    virtual ~Content();
    virtual void Draw() = 0;
    virtual int GetType() const = 0;
    virtual Region &GetBounds(Region &bounds);
    virtual void SetPlaying(bool value) {}
    virtual void Tick(int milliseconds, int elapsed) {}
    virtual void SetTime(int milliseconds) {}
    virtual bool OnKeyDown(Widget &widget, const KeyEvent &event);
    virtual bool OnKeyUp(Widget &widget, const KeyEvent &event);
    virtual bool OnMouseDown(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseUp(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseDblClick(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseMove(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseEnter(Widget &widget);
    virtual bool OnMouseLeave(Widget &widget);
    virtual void OnStateChanged(Widget &widget) {}
    virtual bool IsDragging() { return false; }
    virtual Point GetAnchor();

    Keyframe *keyframe;
};

// A rectangle of a material. Vtable at VA 0x1113aca8.
class Image : public Content {
public:
    DECLARE_MAGMA_POOL(Image)

    Image();
    virtual void Accept(Visitor &visitor);
    virtual void Draw();
    virtual int GetType() const;

    static const int DefaultAddressing;

    void SetMaterial(Material *value) { material = value; }
    void SetBlending(int value) { blending = value; }
    void SetAddressing(int u, int v)
    {
        addressingU = u;
        addressingV = v;
    }

    ImageKeyframe key;
    Material *material;
    int blending : 8;
    int addressingU : 4;
    int addressingV : 4;
};

// Nothing to draw but a size. Vtable at VA 0x1113b8a8.
class Placeholder : public Content {
public:
    DECLARE_MAGMA_POOL(Placeholder)

    Placeholder();
    virtual void Accept(Visitor &visitor);
    virtual void Draw();
    virtual int GetType() const;

    RectKeyframe key;
};

// A drawn rectangle. Vtable at VA 0x1113b8f8.
class RectShape : public Content {
public:
    DECLARE_MAGMA_POOL(RectShape)

    RectShape();
    virtual void Accept(Visitor &visitor);
    virtual void Draw();
    virtual int GetType() const;

    void SetHasOutline(bool value) { hasOutline = value; }
    void SetHasFill(bool value) { hasFill = value; }

    RectShapeKeyframe key;
    bool hasOutline : 1;
    bool hasFill : 1;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_CONTENTS_H
