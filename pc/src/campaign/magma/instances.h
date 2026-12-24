// instances.h -- the contents that show an area of a package
//
// The content types have the names of the library's own name table. Other names are invented.
#ifndef CAMPAIGN_MAGMA_INSTANCES_H
#define CAMPAIGN_MAGMA_INSTANCES_H

#include "children.h"
#include "contents.h"

namespace magma {

// The text or the material that an instance shows in place of a child's own.
struct TextEntry {
    TextEntry(Id inId, const wchar_t *inText) : id(inId), text(inText) {}

    DECLARE_MAGMA_ALLOCATION

    Id id;
    WideString text;
};

struct MaterialEntry {
    MaterialEntry(Id inId, Material *inMaterial) : id(inId), material(inMaterial) {}

    DECLARE_MAGMA_ALLOCATION

    Id id;
    Material *material;
};

class TextEntryVector : public std::vector<TextEntry, Allocator<TextEntry> > {
public:
    DECLARE_MAGMA_ALLOCATION
};

class MaterialEntryVector : public std::vector<MaterialEntry, Allocator<MaterialEntry> > {
public:
    DECLARE_MAGMA_ALLOCATION
};

// Shows another area. Vtable at VA 0x1113b4e0.
class AreaInst : public Content {
public:
    DECLARE_MAGMA_POOL(AreaInst)

    AreaInst();
    virtual ~AreaInst();
    virtual void Accept(Visitor &visitor);
    virtual void Draw();
    virtual int GetType() const;
    virtual Region &GetBounds(Region &bounds);
    virtual void SetPlaying(bool value);
    virtual void Tick(int milliseconds, int elapsed);
    virtual void SetTime(int milliseconds);

    AreaLink &GetLink() { return link; }
    void SetDefaultText(const wchar_t *text) { defaultText = text; }
    void SetDefaultText(const WideString &text) { defaultText = text; }
    void SetDefaultMaterial(Material *material) { defaultMaterial = material; }

    // What the instance shows for a child of the area, by the child's name or number. None gives 0.
    const wchar_t *FindText(Id id) const;
    const wchar_t *FindText(const char *name) const;
    Material *FindMaterial(Id id) const;
    Material *FindMaterial(const char *name) const;
    void SetMaterial(Id id, Material *material);
    void SetMaterial(const char *name, Material *material);
    void SetText(Id id, const wchar_t *text);
    void SetText(Id id, const WideString &text);
    void SetText(const char *name, const WideString &text);

    PositionKeyframe key;
    AreaLink link;
    WideString defaultText;
    Material *defaultMaterial;
    TextEntryVector *texts;
    MaterialEntryVector *materials;

private:
    void SetOverrides(const Child *child) const;
    void ClearOverrides() const;
};

// Shows another area at a time of its own. Vtable at VA 0x1113b6f8.
class AutonomousAreaInst : public AreaInst {
public:
    DECLARE_MAGMA_POOL(AutonomousAreaInst)

    AutonomousAreaInst();
    virtual void Accept(Visitor &visitor);
    virtual void Draw();
    virtual int GetType() const;
    virtual Region &GetBounds(Region &bounds);
    virtual void SetPlaying(bool value) {}
    virtual void Tick(int milliseconds, int elapsed);

    int time;
    bool playing;
};

// Shows an area with a frame for each state of the widget. Vtable at VA 0x1113b6a8.
class ButtonInst : public AutonomousAreaInst {
public:
    DECLARE_MAGMA_POOL(ButtonInst)

    ButtonInst();
    virtual void Accept(Visitor &visitor);
    virtual int GetType() const;
    virtual void SetTime(int milliseconds) {}
    virtual bool OnKeyDown(Widget &widget, const KeyEvent &event);
    virtual bool OnKeyUp(Widget &widget, const KeyEvent &event);
    virtual bool OnMouseDown(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseUp(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseDblClick(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseEnter(Widget &widget);
    virtual bool OnMouseLeave(Widget &widget);
    virtual void OnStateChanged(Widget &widget);
    void SetTakesInput(bool value) { takesInput = value; }

    bool takesInput;
    bool hoversFocused;
    bool needsDblClick;
};

// Vtable at VA 0x1113a700.
class CheckBoxInst : public ButtonInst {
public:
    DECLARE_MAGMA_POOL(CheckBoxInst)

    CheckBoxInst() {}
    virtual void Accept(Visitor &visitor) { visitor.VisitCheckBoxInst(*this); }
    virtual int GetType() const { return CONTENT_CheckBoxInst; }
};

// Vtable at VA 0x1113a750.
class RadioButtonInst : public CheckBoxInst {
public:
    DECLARE_MAGMA_POOL(RadioButtonInst)

    RadioButtonInst() {}
    virtual void Accept(Visitor &visitor) { visitor.VisitRadioButtonInst(*this); }
    virtual int GetType() const { return CONTENT_RadioButtonInst; }
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_INSTANCES_H
