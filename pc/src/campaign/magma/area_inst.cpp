// area_inst.cpp -- the content that shows another area
#include "instances.h"
#include "lookups.h"
#include "render_state.h"

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

namespace magma {

// AreaInst::Accept
void AreaInst::Accept(Visitor &visitor)
{
    visitor.VisitAreaInst(*this);
}

// AreaInst::SetPlaying
void AreaInst::SetPlaying(bool value)
{
    if (link.area)
        link.timing->SetPlaying(link.area, value);
}

// AreaInst::SetTime
void AreaInst::SetTime(int milliseconds)
{
    if (link.area)
        link.timing->SetTime(link.area, milliseconds);
}

// AreaInst::Tick
void AreaInst::Tick(int milliseconds, int elapsed)
{
    if (link.area)
        link.timing->Start(link.area, milliseconds, elapsed);
}

// AreaInst::ClearOverrides
void AreaInst::ClearOverrides() const
{
    renderState->SetTextOverride(0);
    renderState->SetMaterialOverride(0);
}

// AreaInst::FindText
const wchar_t *AreaInst::FindText(Id id) const
{
    if (texts) {
        TextEntryVector::const_iterator it;
        for (it = texts->begin(); it != texts->end(); ++it) {
            if (it->id == id)
                return it->text.c_str();
        }
    }
    return 0;
}

// AreaInst::FindMaterial
Material *AreaInst::FindMaterial(Id id) const
{
    if (materials) {
        MaterialEntryVector::const_iterator it;
        for (it = materials->begin(); it != materials->end(); ++it) {
            if (it->id == id)
                return it->material;
        }
    }
    return 0;
}

// AreaInst::SetOverrides
void AreaInst::SetOverrides(const Child *child) const
{
    const wchar_t *text = FindText(child->GetId());
    if (text)
        renderState->SetTextOverride(text);
    else if (defaultText.empty())
        renderState->SetTextOverride(0);
    else
        renderState->SetTextOverride(defaultText.c_str());
    Material *material = FindMaterial(child->GetId());
    if (material)
        renderState->SetMaterialOverride(material);
    else
        renderState->SetMaterialOverride(defaultMaterial);
}

// AreaInst::FindText
const wchar_t *AreaInst::FindText(const char *name) const
{
    return FindText(HashName(name));
}

// AreaInst::FindMaterial
Material *AreaInst::FindMaterial(const char *name) const
{
    return FindMaterial(HashName(name));
}

// AreaInst::Draw
void AreaInst::Draw()
{
    if (link.area) {
        PositionKeyframe position;
        renderState->Combine(position, *keyframe);
        renderState->PushPosition(position);
        renderState->PushDepth();
        renderState->PushColor();
        renderState->MultiplyColor(LinearColor(keyframe->stateColor));
        int count = link.area->GetChildCount();
        for (int i = 0; i < count; ++i) {
            Child *child = link.area->GetChild(i);
            SetOverrides(child);
            child->Draw();
            ClearOverrides();
        }
        renderState->PopColor();
        renderState->PopPosition();
        renderState->PopDepth();
    }
}

// AreaInst::GetBounds
Region &AreaInst::GetBounds(Region &bounds)
{
    if (link.area) {
        bounds.left = bounds.right = bounds.top = bounds.bottom = 0;
        Region childBounds;
        for (int i = 0; i < link.area->GetChildCount(); ++i) {
            Child *child = link.area->GetChild(i);
            SetOverrides(child);
            child->content->GetBounds(childBounds);
            bounds.left = MIN(bounds.left, childBounds.left);
            bounds.right = MAX(bounds.right, childBounds.right);
            bounds.top = MIN(bounds.top, childBounds.top);
            bounds.bottom = MAX(bounds.bottom, childBounds.bottom);
            ClearOverrides();
        }
        const PositionKeyframe *origin = static_cast<const PositionKeyframe *>(keyframe);
        bounds.Translate(origin->position.x, origin->position.y);
    }
    return bounds;
}

// AreaInst::AreaInst
AreaInst::AreaInst()
    : Content(&key), defaultMaterial(0), texts(0), materials(0)
{
}

// AreaInst::GetType
int AreaInst::GetType() const
{
    return CONTENT_AreaInst;
}

// AreaInst::SetMaterial
void AreaInst::SetMaterial(Id id, Material *material)
{
    if (!materials)
        materials = new MaterialEntryVector;
    MaterialEntryVector::iterator it;
    for (it = materials->begin(); it != materials->end(); ++it) {
        if (it->id == id)
            break;
    }
    if (it != materials->end())
        it->material = material;
    else
        materials->push_back(MaterialEntry(id, material));
}

// AreaInst::SetMaterial
void AreaInst::SetMaterial(const char *name, Material *material)
{
    SetMaterial(HashName(name), material);
}

// AreaInst::SetText
void AreaInst::SetText(Id id, const wchar_t *text)
{
    if (!texts)
        texts = new TextEntryVector;
    TextEntryVector::iterator it;
    for (it = texts->begin(); it != texts->end(); ++it) {
        if (it->id == id)
            break;
    }
    if (it != texts->end())
        it->text = text;
    else
        texts->push_back(TextEntry(id, text));
}

// AreaInst::SetText
void AreaInst::SetText(Id id, const WideString &text)
{
    SetText(id, text.c_str());
}

// AreaInst::~AreaInst
AreaInst::~AreaInst()
{
    delete texts;
    delete materials;
}

// AreaInst::SetText
void AreaInst::SetText(const char *name, const WideString &text)
{
    SetText(HashName(name), text.c_str());
}

} // namespace magma
