// binary_reader.cpp -- reads a package from its binary file
#include "binary_reader.h"
#include "link_visitor.h"
#include "lookups.h"
#include "manager.h"
#include <string.h>

namespace magma {

// BinaryReader::BinaryReader
BinaryReader::BinaryReader(Package *inPackage, const char *inDirectory,
                           const PackageList &inPackages)
    : package(inPackage), packages(inPackages), errorCount(0), access(0), file(0), stream(0),
        buffer(0),
      bufferSize(0), bufferFree(true)
{
    directory = inDirectory;
}

// BinaryReader::Close
void BinaryReader::Close()
{
    delete stream;
    stream = 0;
    if (file) {
        file->Close();
        delete file;
        file = 0;
    }
    delete access;
    access = 0;
}

// BinaryReader::ReadHeader
bool BinaryReader::ReadHeader()
{
    bool valid = false;
    char signature[6];
    signature[5] = 0;
    stream->Read(signature, 5);
    if (strcmp(signature, fileSignature) == 0) {
        unsigned int marker;
        *stream >> marker;
        if ((unsigned char)(marker >> 24) == 0xab) {
            unsigned int version;
            *stream >> version;
            if (version == 9) {
                bool unused;
                *stream >> unused;
                valid = true;
            }
        }
    }
    return valid;
}

// BinaryReader::VisitArea
void BinaryReader::VisitArea(Area &area)
{
    unsigned int id;
    int framesPerSecond, frame, count;
    *stream >> id >> framesPerSecond >> frame >> count;
    area.SetId(Id(id));
    area.SetMillisecondsPerFrame(1000 / framesPerSecond);
    area.SetTime(frame * area.GetMillisecondsPerFrame(), true);
    area.ReserveChildren(count);
    for (int i = 0; i < count; ++i) {
        int type;
        *stream >> type;
        Child *child = GetObjectFactory()->CreateChild(type);
        child->Accept(*this);
        area.AddChild(child);
        area.SetTime(0, false);
    }
}

// BinaryReader::VisitRectShape
void BinaryReader::VisitRectShape(RectShape &shape)
{
    bool hasOutline, hasFill;
    *stream >> hasOutline >> hasFill;
    shape.SetHasOutline(hasOutline != false);
    shape.SetHasFill(hasFill != false);
}

// BinaryReader::VisitList
void BinaryReader::VisitList(List &list)
{
    unsigned int id;
    char spacing;
    bool wraps;
    unsigned char lineLimit;
    int orientation;
    *stream >> spacing >> wraps >> lineLimit >> orientation;
    list.SetSpacing(spacing);
    list.SetWraps(wraps == true);
    list.SetLineLimit(lineLimit);
    list.SetOrientation(orientation);
    bool hasSlider;
    *stream >> hasSlider;
    if (hasSlider) {
        *stream >> id;
        list.SetSliderId(id);
    }
    bool hasLine;
    *stream >> hasLine;
    if (hasLine)
        list.GetLineLink().Accept(*this);
    bool hasUp;
    *stream >> hasUp;
    if (hasUp)
        list.GetUpLink().Accept(*this);
    bool hasDown;
    *stream >> hasDown;
    if (hasDown)
        list.GetDownLink().Accept(*this);
}

// BinaryReader::VisitEditBox
void BinaryReader::VisitEditBox(EditBox &editBox)
{
    int limit;
    *stream >> limit;
    editBox.SetLimit(limit);
    bool hasMask;
    *stream >> hasMask;
    if (hasMask) {
        wchar_t mask;
        stream->Read(&mask, 1);
        editBox.SetMask(mask);
    }
    bool hasBackground;
    *stream >> hasBackground;
    if (hasBackground)
        editBox.GetBackground().Accept(*this);
    bool hasCaret;
    *stream >> hasCaret;
    if (hasCaret)
        editBox.GetCaret().Accept(*this);
}

// BinaryReader::VisitSlider
void BinaryReader::VisitSlider(Slider &slider)
{
    int rangeMin, rangeMax, margin, orientation, order;
    bool snapping;
    *stream >> rangeMin >> rangeMax >> margin >> orientation >> order >> snapping;
    slider.SetRange(rangeMin, rangeMax);
    slider.SetMargin(margin);
    slider.SetOrientation(orientation);
    slider.SetOrder(order);
    slider.SetSnapping(snapping == true);
    bool hasHeader;
    *stream >> hasHeader;
    if (hasHeader)
        slider.GetHeader().Accept(*this);
    bool hasFooter;
    *stream >> hasFooter;
    if (hasFooter)
        slider.GetFooter().Accept(*this);
    bool hasKnob;
    *stream >> hasKnob;
    if (hasKnob)
        slider.GetKnob().Accept(*this);
    bool hasHandle;
    *stream >> hasHandle;
    if (hasHandle)
        slider.GetHandle().Accept(*this);
}

// BinaryReader::VisitAutonomousAreaInst
void BinaryReader::VisitAutonomousAreaInst(AutonomousAreaInst &instance)
{
    VisitAreaInst(instance);
}

// BinaryReader::VisitButtonInst
void BinaryReader::VisitButtonInst(ButtonInst &instance)
{
    VisitAutonomousAreaInst(instance);
}

// BinaryReader::VisitCheckBoxInst
void BinaryReader::VisitCheckBoxInst(CheckBoxInst &instance)
{
    VisitButtonInst(instance);
}

// BinaryReader::VisitRadioButtonInst
void BinaryReader::VisitRadioButtonInst(RadioButtonInst &instance)
{
    VisitButtonInst(instance);
}

// BinaryReader::VisitPage
void BinaryReader::VisitPage(Page &page)
{
    VisitArea(page);
    LinkNeighbors(&page);
    LinkSliders(&page);
}

// BinaryReader::VisitCursor
void BinaryReader::VisitCursor(Cursor &cursor)
{
    VisitArea(cursor);
    Point position;
    *stream >> position.x >> position.y;
    cursor.SetHotSpot(position);
}

// BinaryReader::VisitCheckButton
void BinaryReader::VisitCheckButton(CheckButton &button)
{
    VisitWidget(button);
}

// BinaryReader::VisitRadioButton
void BinaryReader::VisitRadioButton(RadioButton &button)
{
    VisitWidget(button);
}

// BinaryReader::VisitKeyframe
void BinaryReader::VisitKeyframe(Keyframe &keyframe)
{
    unsigned int color;
    *stream >> color;
    keyframe.SetStateColor(color);
}

// BinaryReader::VisitPositionKeyframe
void BinaryReader::VisitPositionKeyframe(PositionKeyframe &keyframe)
{
    VisitKeyframe(keyframe);
    short x, y;
    *stream >> x >> y;
    keyframe.position.x = x;
    keyframe.position.y = y;
}

// BinaryReader::VisitRectKeyframe
void BinaryReader::VisitRectKeyframe(RectKeyframe &keyframe)
{
    VisitKeyframe(keyframe);
    *stream >> keyframe.region.left >> keyframe.region.right >> keyframe.region.top >> keyframe.region.bottom;
}

// BinaryReader::VisitTextKeyframe
void BinaryReader::VisitTextKeyframe(TextKeyframe &keyframe)
{
    VisitRectKeyframe(keyframe);
    unsigned int textColor;
    *stream >> textColor;
    unsigned short height;
    char shadowOffsetX, shadowOffsetY;
    float offsetY;
    short scrollOffset, leading, tracking;
    *stream >> height >> shadowOffsetX >> shadowOffsetY >> offsetY >> scrollOffset >> leading >> tracking;
    keyframe.SetHeight(height);
    keyframe.SetOffsetY(offsetY);
    keyframe.SetScrollOffset(scrollOffset);
    keyframe.SetLeading(leading);
    keyframe.SetTracking(tracking);
}

// BinaryReader::VisitImageKeyframe
void BinaryReader::VisitImageKeyframe(ImageKeyframe &keyframe)
{
    VisitRectKeyframe(keyframe);
    float rotation, tilingX, tilingY, offsetX, offsetY;
    *stream >> rotation >> tilingX >> tilingY >> offsetX >> offsetY;
    keyframe.SetRotation(rotation);
    keyframe.SetTilingX(tilingX);
    keyframe.SetTilingY(tilingY);
    keyframe.SetOffsetX(offsetX);
    keyframe.SetOffsetY(offsetY);
    for (int i = 0; i < 4; ++i) {
        unsigned int color;
        *stream >> color;
        keyframe.SetStateColor(color);
    }
}

// BinaryReader::VisitRectShapeKeyframe
void BinaryReader::VisitRectShapeKeyframe(RectShapeKeyframe &keyframe)
{
    VisitRectKeyframe(keyframe);
    float rotation;
    unsigned char outlineWeight;
    unsigned int fillColor;
    *stream >> rotation >> outlineWeight >> fillColor;
    keyframe.SetRotation(rotation);
    keyframe.SetOutlineWeight(outlineWeight);
    keyframe.SetFillColor(fillColor);
}

// BinaryReader::VisitTimedKey
void BinaryReader::VisitTimedKey(TimedKey &key)
{
    int frame, interpolation;
    *stream >> frame >> interpolation;
    key.SetFrame(frame);
    key.SetInterpolation(interpolation);
    key.value->Accept(*this);
    unsigned int count;
    *stream >> count;
    key.ReserveActions(count);
    for (unsigned int i = 0; i < count; ++i) {
        int type;
        *stream >> type;
        Action *action = GetObjectFactory()->CreateAction(type);
        action->Accept(*this);
        key.AddAction(action);
    }
}

// BinaryReader::VisitGotoFrameAction
void BinaryReader::VisitGotoFrameAction(GotoFrameAction &action)
{
    action.GetLink().Accept(*this);
    int frame;
    *stream >> frame;
    action.SetFrame(frame);
}

// BinaryReader::VisitContinueAction
void BinaryReader::VisitContinueAction(ContinueAction &action)
{
    action.GetLink().Accept(*this);
}

// BinaryReader::VisitStopAction
void BinaryReader::VisitStopAction(StopAction &action)
{
    action.GetLink().Accept(*this);
}

// BinaryReader::VisitPushPageAction
void BinaryReader::VisitPushPageAction(PushPageAction &action)
{
    action.GetLink().Accept(*this);
    bool topLevel;
    char priority;
    *stream >> topLevel >> priority;
    action.SetTopLevel(topLevel == true);
    action.SetPriority(priority);
}

// BinaryReader::VisitPopPageAction
void BinaryReader::VisitPopPageAction(PopPageAction &action)
{
    char maxPriority;
    *stream >> maxPriority;
    action.SetMaxPriority(maxPriority);
}

// BinaryReader::VisitActionEventHandler
void BinaryReader::VisitActionEventHandler(ActionEventHandler &handler)
{
    for (int event = 0; event < EVENT_Count; ++event) {
        int count;
        *stream >> count;
        handler.ReserveActions(count, event);
        for (int i = 0; i < count; ++i) {
            int type;
            *stream >> type;
            Action *action = GetObjectFactory()->CreateAction(type);
            action->Accept(*this);
            handler.AddAction(action, event);
        }
    }
}

// BinaryReader::VisitExternalFont
void BinaryReader::VisitExternalFont(ExternalFont &font)
{
    int size, offsetY;
    *stream >> size >> offsetY;
    font.SetSize(size, GlyphMargins());
    font.SetOffsetY(offsetY);
}

// BinaryReader::VisitWidget
void BinaryReader::VisitWidget(Widget &widget)
{
    VisitChild(widget);
    int i;
    for (i = 0; i < DIRECTION_Count; ++i) {
        bool hasNeighbor;
        *stream >> hasNeighbor;
        if (hasNeighbor) {
            unsigned int id;
            *stream >> id;
            widget.SetNeighborId(i, Id(id));
        }
    }
    bool isDefault;
    int count;
    *stream >> isDefault >> count;
    widget.SetDefault(isDefault == true);
    for (i = 0; i < count; ++i) {
        int type;
        *stream >> type;
        WidgetHandler *handler = GetObjectFactory()->CreateHandler(type);
        handler->Accept(*this);
        widget.PushHandler(handler);
    }
}

// BinaryReader::EnableMaterialPool
void BinaryReader::EnableMaterialPool(bool value)
{
    Material::pool.SetEnabled(value);
}

// BinaryReader::EnableAreaPool
void BinaryReader::EnableAreaPool(bool value)
{
    Area::pool.SetEnabled(value);
}

// BinaryReader::EnablePagePool
void BinaryReader::EnablePagePool(bool value)
{
    Page::pool.SetEnabled(value);
}

// BinaryReader::EnableButtonAreaPool
void BinaryReader::EnableButtonAreaPool(bool value)
{
    ButtonArea::pool.SetEnabled(value);
}

// BinaryReader::EnableCheckBoxAreaPool
void BinaryReader::EnableCheckBoxAreaPool(bool value)
{
    CheckBoxArea::pool.SetEnabled(value);
}

// BinaryReader::EnableCursorPool
void BinaryReader::EnableCursorPool(bool value)
{
    Cursor::pool.SetEnabled(value);
}

// BinaryReader::EnableChildPool
void BinaryReader::EnableChildPool(bool value)
{
    Child::pool.SetEnabled(value);
}

// BinaryReader::EnableWidgetPool
void BinaryReader::EnableWidgetPool(bool value)
{
    Widget::pool.SetEnabled(value);
}

// BinaryReader::EnableCheckButtonPool
void BinaryReader::EnableCheckButtonPool(bool value)
{
    CheckButton::pool.SetEnabled(value);
}

// BinaryReader::EnableRadioButtonPool
void BinaryReader::EnableRadioButtonPool(bool value)
{
    RadioButton::pool.SetEnabled(value);
}

// BinaryReader::EnablePositionKeyframePool
void BinaryReader::EnablePositionKeyframePool(bool value)
{
    PositionKeyframe::pool.SetEnabled(value);
}

// BinaryReader::EnableRectKeyframePool
void BinaryReader::EnableRectKeyframePool(bool value)
{
    RectKeyframe::pool.SetEnabled(value);
}

// BinaryReader::EnableTextKeyframePool
void BinaryReader::EnableTextKeyframePool(bool value)
{
    TextKeyframe::pool.SetEnabled(value);
}

// BinaryReader::EnableImageKeyframePool
void BinaryReader::EnableImageKeyframePool(bool value)
{
    ImageKeyframe::pool.SetEnabled(value);
}

// BinaryReader::EnableRectShapeKeyframePool
void BinaryReader::EnableRectShapeKeyframePool(bool value)
{
    RectShapeKeyframe::pool.SetEnabled(value);
}

// BinaryReader::EnableImagePool
void BinaryReader::EnableImagePool(bool value)
{
    Image::pool.SetEnabled(value);
}

// BinaryReader::EnableTextPool
void BinaryReader::EnableTextPool(bool value)
{
    Text::pool.SetEnabled(value);
}

// BinaryReader::EnableRectShapePool
void BinaryReader::EnableRectShapePool(bool value)
{
    RectShape::pool.SetEnabled(value);
}

// BinaryReader::EnableEditBoxPool
void BinaryReader::EnableEditBoxPool(bool value)
{
    EditBox::pool.SetEnabled(value);
}

// BinaryReader::EnableListPool
void BinaryReader::EnableListPool(bool value)
{
    List::pool.SetEnabled(value);
}

// BinaryReader::EnableSliderPool
void BinaryReader::EnableSliderPool(bool value)
{
    Slider::pool.SetEnabled(value);
}

// BinaryReader::EnablePlaceholderPool
void BinaryReader::EnablePlaceholderPool(bool value)
{
    Placeholder::pool.SetEnabled(value);
}

// BinaryReader::EnableAreaInstPool
void BinaryReader::EnableAreaInstPool(bool value)
{
    AreaInst::pool.SetEnabled(value);
}

// BinaryReader::EnableAutonomousAreaInstPool
void BinaryReader::EnableAutonomousAreaInstPool(bool value)
{
    AutonomousAreaInst::pool.SetEnabled(value);
}

// BinaryReader::EnableButtonInstPool
void BinaryReader::EnableButtonInstPool(bool value)
{
    ButtonInst::pool.SetEnabled(value);
}

// BinaryReader::EnableCheckBoxInstPool
void BinaryReader::EnableCheckBoxInstPool(bool value)
{
    CheckBoxInst::pool.SetEnabled(value);
}

// BinaryReader::EnableRadioButtonInstPool
void BinaryReader::EnableRadioButtonInstPool(bool value)
{
    RadioButtonInst::pool.SetEnabled(value);
}

// BinaryReader::EnableGotoFrameActionPool
void BinaryReader::EnableGotoFrameActionPool(bool value)
{
    GotoFrameAction::pool.SetEnabled(value);
}

// BinaryReader::EnableContinueActionPool
void BinaryReader::EnableContinueActionPool(bool value)
{
    ContinueAction::pool.SetEnabled(value);
}

// BinaryReader::EnableStopActionPool
void BinaryReader::EnableStopActionPool(bool value)
{
    StopAction::pool.SetEnabled(value);
}

// BinaryReader::EnablePushPageActionPool
void BinaryReader::EnablePushPageActionPool(bool value)
{
    PushPageAction::pool.SetEnabled(value);
}

// BinaryReader::EnablePopPageActionPool
void BinaryReader::EnablePopPageActionPool(bool value)
{
    PopPageAction::pool.SetEnabled(value);
}

// BinaryReader::EnableActionEventHandlerPool
void BinaryReader::EnableActionEventHandlerPool(bool value)
{
    ActionEventHandler::pool.SetEnabled(value);
}

// BinaryReader::EnableTimedKeyPool
void BinaryReader::EnableTimedKeyPool(bool value)
{
    TimedKey::pool.SetEnabled(value);
}

// BinaryReader::EnableActionVectorPool
void BinaryReader::EnableActionVectorPool(bool value)
{
    ActionVector::pool.SetEnabled(value);
}

// BinaryReader::EnableTimedKeyVectorPool
void BinaryReader::EnableTimedKeyVectorPool(bool value)
{
    TimedKeyVector::pool.SetEnabled(value);
}

// BinaryReader::VisitMaterial
void BinaryReader::VisitMaterial(Material &material)
{
    unsigned int id;
    *stream >> id;
    material.SetId(Id(id));
    unsigned int length;
    *stream >> length;
    if (length > 0) {
        char *characters = GetBuffer(length + 1);
        characters[length] = 0;
        stream->Read(characters, length);
        material.Load(package, directory.c_str(), characters);
        ReleaseBuffer();
    }
    Region region;
    *stream >> region.left >> region.top >> region.right >> region.bottom;
    material.SetRegion(region);
}

// BinaryReader::VisitButtonArea
void BinaryReader::VisitButtonArea(ButtonArea &area)
{
    VisitArea(area);
    for (int i = 0; i < 5; ++i) {
        int frame;
        *stream >> frame;
        area.SetStateFrame(i, frame);
    }
}

// BinaryReader::VisitCheckBoxArea
void BinaryReader::VisitCheckBoxArea(CheckBoxArea &area)
{
    VisitArea(area);
    for (int i = 0; i < 10; ++i) {
        int frame;
        *stream >> frame;
        area.SetStateFrame(i, frame);
    }
}

// BinaryReader::~BinaryReader
BinaryReader::~BinaryReader()
{
    Free(buffer);
}

// BinaryReader::VisitChild
void BinaryReader::VisitChild(Child &child)
{
    unsigned int id;
    *stream >> id;
    child.SetId(Id(id));
    bool hidden;
    int maskMode;
    *stream >> hidden >> maskMode;
    child.SetHidden(hidden);
    child.SetMaskMode(maskMode);
    bool constant;
    int count;
    *stream >> constant >> count;
    if (constant) {
        EnablePositionKeyframePool(false);
        EnableRectKeyframePool(false);
        EnableImageKeyframePool(false);
        EnableTextKeyframePool(false);
        EnableRectShapeKeyframePool(false);
        TimedKey key(GetObjectFactory()->CreateKeyframe(child.content->GetType()));
        EnablePositionKeyframePool(true);
        EnableRectKeyframePool(true);
        EnableImageKeyframePool(true);
        EnableTextKeyframePool(true);
        EnableRectShapeKeyframePool(true);
        key.Accept(*this);
        child.content->keyframe->CopyFrom(*key.value);
        child.SetConstant();
    } else {
        child.ReserveKeys(count);
        for (int i = 0; i < count; ++i) {
            TimedKey *key = new TimedKey(GetObjectFactory()->CreateKeyframe(child.content->GetType()));
            key->Accept(*this);
            child.AddKey(key);
        }
    }
    child.content->Accept(*this);
}

// BinaryReader::Load
bool BinaryReader::Load(const String &fileName)
{
    access = GetHost()->CreateFileAccess();
    String path = directory;
    if (fileName.c_str()[0] != '\\')
        path += "\\";
    path += fileName;
    file = new File(path, access);
    if (file->Open()) {
        stream = GetObjectFactory()->CreateInputStream();
        stream->SetFile(file);
        if (ReadHeader())
            return true;
        Close();
    } else {
        delete file;
        file = 0;
    }
    return false;
}

// BinaryReader::VisitText
void BinaryReader::VisitText(Text &text)
{
    unsigned int fontLength;
    *stream >> fontLength;
    if (fontLength > 0) {
        char *characters = GetBuffer(fontLength + 1);
        characters[fontLength] = 0;
        stream->Read(characters, fontLength);
        String fontName(characters);
        ReleaseBuffer();
        String packageName;
        unsigned int length;
        *stream >> length;
        if (length > 0) {
            char *characters = GetBuffer(length + 1);
            characters[length] = 0;
            stream->Read(characters, length);
            packageName = characters;
            ReleaseBuffer();
        } else {
            packageName = package->name;
        }
        Package *source;
        if (_stricmp(packageName.c_str(), package->name.c_str()) == 0)
            source = package;
        else
            source = FindPackage(packages, packageName.c_str());
        Font *font = 0;
        if (source)
            font = source->GetFont(fontName.c_str());
        if (!font)
            ++errorCount;
        text.SetFont(font);
    }
    int alignment;
    *stream >> alignment;
    text.SetAlignment(alignment);
    bool bold, underlined, italics, wrapping, clipping, ellipsis, autoSized;
    *stream >> bold >> italics >> underlined >> wrapping >> clipping >> ellipsis >> autoSized;
    text.SetBold(bold == true);
    text.SetUnderlined(underlined == true);
    text.SetItalics(italics == true);
    text.SetWrapping(wrapping == true);
    text.SetClipping(clipping == true);
    text.SetEllipsis(ellipsis == true);
    text.SetAutoSized(autoSized == true);
    unsigned int count;
    *stream >> count;
    wchar_t *shown = (wchar_t *)GetBuffer((count + 1) * sizeof(wchar_t));
    shown[count] = 0;
    stream->Read(shown, count);
    text.SetText(shown);
    ReleaseBuffer();
    bool hasSlider;
    *stream >> hasSlider;
    if (hasSlider) {
        unsigned int id;
        *stream >> id;
        text.SetSliderId(id);
    }
}

// BinaryReader::VisitImage
void BinaryReader::VisitImage(Image &image)
{
    bool hasMaterial;
    *stream >> hasMaterial;
    if (hasMaterial) {
        unsigned int id;
        *stream >> id;
        Id materialId(id);
        String packageName;
        unsigned int length;
        *stream >> length;
        if (length > 0) {
            char *characters = GetBuffer(length + 1);
            characters[length] = 0;
            stream->Read(characters, length);
            packageName = characters;
            ReleaseBuffer();
        } else {
            packageName = package->name;
        }
        Package *source;
        if (_stricmp(packageName.c_str(), package->name.c_str()) == 0)
            source = package;
        else
            source = FindPackage(packages, packageName.c_str());
        Material *material = 0;
        if (source)
            material = source->FindMaterial(materialId);
        if (!material)
            ++errorCount;
        image.SetMaterial(material);
    }
    int blending;
    *stream >> blending;
    image.SetBlending(blending);
    int addressingU, addressingV;
    *stream >> addressingU >> addressingV;
    image.SetAddressing(addressingU, addressingV);
}

// BinaryReader::VisitAreaInst
void BinaryReader::VisitAreaInst(AreaInst &instance)
{
    unsigned int count;
    *stream >> count;
    wchar_t *shown = (wchar_t *)GetBuffer((count + 1) * sizeof(wchar_t));
    shown[count] = 0;
    stream->Read(shown, count);
    instance.SetDefaultText(shown);
    ReleaseBuffer();
    bool hasMaterial;
    *stream >> hasMaterial;
    if (hasMaterial) {
        unsigned int id;
        *stream >> id;
        Id materialId(id);
        String packageName;
        unsigned int length;
        *stream >> length;
        if (length > 0) {
            char *characters = GetBuffer(length + 1);
            characters[length] = 0;
            stream->Read(characters, length);
            packageName = characters;
            ReleaseBuffer();
        } else {
            packageName = package->name;
        }
        Package *source;
        if (_stricmp(packageName.c_str(), package->name.c_str()) == 0)
            source = package;
        else
            source = FindPackage(packages, packageName.c_str());
        Material *material = 0;
        if (source)
            material = source->FindMaterial(materialId);
        if (!material)
            ++errorCount;
        instance.SetDefaultMaterial(material);
    }
    bool hasLink;
    *stream >> hasLink;
    if (hasLink)
        instance.GetLink().Accept(*this);
}

// BinaryReader::VisitAreaLink
void BinaryReader::VisitAreaLink(AreaLink &link)
{
    int timing;
    *stream >> timing;
    link.SetTiming(timing);
    unsigned int length;
    *stream >> length;
    if (length > 0) {
        char *characters = GetBuffer(length + 1);
        characters[length] = 0;
        stream->Read(characters, length);
        link.GetNames()->packageName = characters;
        ReleaseBuffer();
    } else {
        link.GetNames()->packageName = package->name;
    }
    bool hasArea;
    *stream >> hasArea;
    if (hasArea) {
        unsigned int id;
        *stream >> id;
        link.GetNames()->areaId = Id(id);
    }
}

// BinaryReader::ReserveMaterials
void BinaryReader::ReserveMaterials(unsigned int count)
{
    Material::pool.Reserve(count, 0);
}

// BinaryReader::ReserveAreas
void BinaryReader::ReserveAreas(unsigned int count)
{
    Area::pool.Reserve(count, 0);
}

// BinaryReader::ReservePages
void BinaryReader::ReservePages(unsigned int count)
{
    Page::pool.Reserve(count, 0);
}

// BinaryReader::ReserveButtonAreas
void BinaryReader::ReserveButtonAreas(unsigned int count)
{
    ButtonArea::pool.Reserve(count, 0);
}

// BinaryReader::ReserveCheckBoxAreas
void BinaryReader::ReserveCheckBoxAreas(unsigned int count)
{
    CheckBoxArea::pool.Reserve(count, 0);
}

// BinaryReader::ReserveCursors
void BinaryReader::ReserveCursors(unsigned int count)
{
    Cursor::pool.Reserve(count, 0);
}

// BinaryReader::ReserveChilds
void BinaryReader::ReserveChilds(unsigned int count)
{
    Child::pool.Reserve(count, 0);
}

// BinaryReader::ReserveWidgets
void BinaryReader::ReserveWidgets(unsigned int count)
{
    Widget::pool.Reserve(count, 0);
}

// BinaryReader::ReserveCheckButtons
void BinaryReader::ReserveCheckButtons(unsigned int count)
{
    CheckButton::pool.Reserve(count, 0);
}

// BinaryReader::ReserveRadioButtons
void BinaryReader::ReserveRadioButtons(unsigned int count)
{
    RadioButton::pool.Reserve(count, 0);
}

// BinaryReader::ReservePositionKeyframes
void BinaryReader::ReservePositionKeyframes(unsigned int count)
{
    PositionKeyframe::pool.Reserve(count, 0);
}

// BinaryReader::ReserveRectKeyframes
void BinaryReader::ReserveRectKeyframes(unsigned int count)
{
    RectKeyframe::pool.Reserve(count, 0);
}

// BinaryReader::ReserveTextKeyframes
void BinaryReader::ReserveTextKeyframes(unsigned int count)
{
    TextKeyframe::pool.Reserve(count, 0);
}

// BinaryReader::ReserveImageKeyframes
void BinaryReader::ReserveImageKeyframes(unsigned int count)
{
    ImageKeyframe::pool.Reserve(count, 0);
}

// BinaryReader::ReserveRectShapeKeyframes
void BinaryReader::ReserveRectShapeKeyframes(unsigned int count)
{
    RectShapeKeyframe::pool.Reserve(count, 0);
}

// BinaryReader::ReserveImages
void BinaryReader::ReserveImages(unsigned int count)
{
    Image::pool.Reserve(count, 0);
}

// BinaryReader::ReserveTexts
void BinaryReader::ReserveTexts(unsigned int count)
{
    Text::pool.Reserve(count, 0);
}

// BinaryReader::ReserveRectShapes
void BinaryReader::ReserveRectShapes(unsigned int count)
{
    RectShape::pool.Reserve(count, 0);
}

// BinaryReader::ReserveEditBoxs
void BinaryReader::ReserveEditBoxs(unsigned int count)
{
    EditBox::pool.Reserve(count, 0);
}

// BinaryReader::ReserveLists
void BinaryReader::ReserveLists(unsigned int count)
{
    List::pool.Reserve(count, 0);
}

// BinaryReader::ReserveSliders
void BinaryReader::ReserveSliders(unsigned int count)
{
    Slider::pool.Reserve(count, 0);
}

// BinaryReader::ReservePlaceholders
void BinaryReader::ReservePlaceholders(unsigned int count)
{
    Placeholder::pool.Reserve(count, 0);
}

// BinaryReader::ReserveAreaInsts
void BinaryReader::ReserveAreaInsts(unsigned int count)
{
    AreaInst::pool.Reserve(count, 0);
}

// BinaryReader::ReserveAutonomousAreaInsts
void BinaryReader::ReserveAutonomousAreaInsts(unsigned int count)
{
    AutonomousAreaInst::pool.Reserve(count, 0);
}

// BinaryReader::ReserveButtonInsts
void BinaryReader::ReserveButtonInsts(unsigned int count)
{
    ButtonInst::pool.Reserve(count, 0);
}

// BinaryReader::ReserveCheckBoxInsts
void BinaryReader::ReserveCheckBoxInsts(unsigned int count)
{
    CheckBoxInst::pool.Reserve(count, 0);
}

// BinaryReader::ReserveRadioButtonInsts
void BinaryReader::ReserveRadioButtonInsts(unsigned int count)
{
    RadioButtonInst::pool.Reserve(count, 0);
}

// BinaryReader::ReserveGotoFrameActions
void BinaryReader::ReserveGotoFrameActions(unsigned int count)
{
    GotoFrameAction::pool.Reserve(count, 0);
}

// BinaryReader::ReserveContinueActions
void BinaryReader::ReserveContinueActions(unsigned int count)
{
    ContinueAction::pool.Reserve(count, 0);
}

// BinaryReader::ReserveStopActions
void BinaryReader::ReserveStopActions(unsigned int count)
{
    StopAction::pool.Reserve(count, 0);
}

// BinaryReader::ReservePushPageActions
void BinaryReader::ReservePushPageActions(unsigned int count)
{
    PushPageAction::pool.Reserve(count, 0);
}

// BinaryReader::ReservePopPageActions
void BinaryReader::ReservePopPageActions(unsigned int count)
{
    PopPageAction::pool.Reserve(count, 0);
}

// BinaryReader::ReserveActionEventHandlers
void BinaryReader::ReserveActionEventHandlers(unsigned int count)
{
    ActionEventHandler::pool.Reserve(count, 0);
}

// BinaryReader::ReserveTimedKeys
void BinaryReader::ReserveTimedKeys(unsigned int count)
{
    TimedKey::pool.Reserve(count, 0);
}

// BinaryReader::ReserveActionVectors
void BinaryReader::ReserveActionVectors(unsigned int count)
{
    ActionVector::pool.Reserve(count, 0);
}

// BinaryReader::ReserveTimedKeyVectors
void BinaryReader::ReserveTimedKeyVectors(unsigned int count)
{
    TimedKeyVector::pool.Reserve(count, 0);
}

// BinaryReader::VisitPackage
void BinaryReader::VisitPackage(Package &inPackage)
{
    unsigned int nameLength;

    package = &inPackage;
    errorCount = 0;
    *stream >> nameLength;
    if (nameLength > 0) {
        char *characters = GetBuffer(nameLength + 1);
        characters[nameLength] = 0;
        stream->Read(characters, nameLength);
        inPackage.name = String(characters);
        ReleaseBuffer();
    }

    short width, height;
    *stream >> width >> height;
    inPackage.SetPageSize(width, height);

    unsigned int materialCount;
    *stream >> materialCount;
    ReserveMaterials(materialCount);
    inPackage.materials.reserve(materialCount);
    unsigned int i;
    for (i = 0; i < materialCount; ++i) {
        Material *material = GetObjectFactory()->CreateMaterial();
        material->Accept(*this);
        inPackage.materials.push_back(material);
    }
    EnableMaterialPool(false);

    String fontDirectory = directory + "\\Fonts\\";
    unsigned int substituteCount;
    *stream >> substituteCount;
    for (i = 0; i < substituteCount; ++i) {
        int type;
        *stream >> type;
        Font *font = GetFontManager()->CreateFont(type);
        unsigned int length;
        *stream >> length;
        char *characters = GetBuffer(length + 1);
        characters[length] = 0;
        stream->Read(characters, length);
        if (font) {
            font->Load(fontDirectory.c_str(), characters, &inPackage);
            font->Accept(*this);
        }
        ReleaseBuffer();
        unsigned int replacedLength;
        *stream >> replacedLength;
        characters = GetBuffer(replacedLength + 1);
        characters[replacedLength] = 0;
        stream->Read(characters, replacedLength);
        if (font)
            inPackage.AddFontSubstitute(characters, font);
        ReleaseBuffer();
    }

    unsigned int fontCount;
    *stream >> fontCount;
    GetFontManager()->SetDirectory(fontDirectory);
    for (i = 0; i < fontCount; ++i) {
        int type;
        unsigned int length;
        *stream >> type >> length;
        char *characters = GetBuffer(length + 1);
        characters[length] = 0;
        stream->Read(characters, length);
        if (!inPackage.FindFontSubstitute(characters)) {
            FontReference font = GetFontManager()->GetFont(characters, type, &inPackage);
            ReleaseBuffer();
            if (font.object) {
                font.object->Accept(*this);
                inPackage.fonts.push_back(font);
            }
        }
        ReleaseBuffer();
    }

    int counts[35];
    for (i = 0; i < 35; ++i)
        *stream >> counts[i];
    ReserveAreas(counts[0]);
    ReservePages(counts[1]);
    ReserveButtonAreas(counts[2]);
    ReserveCheckBoxAreas(counts[3]);
    ReserveCursors(counts[4]);
    ReserveChilds(counts[5]);
    ReserveWidgets(counts[6]);
    ReserveCheckButtons(counts[7]);
    ReserveRadioButtons(counts[8]);
    ReservePositionKeyframes(counts[9]);
    ReserveRectKeyframes(counts[10]);
    ReserveTextKeyframes(counts[11]);
    ReserveImageKeyframes(counts[12]);
    ReserveRectShapeKeyframes(counts[13]);
    ReserveImages(counts[14]);
    ReserveTexts(counts[15]);
    ReserveRectShapes(counts[16]);
    ReserveEditBoxs(counts[17]);
    ReserveLists(counts[18]);
    ReserveSliders(counts[19]);
    ReservePlaceholders(counts[20]);
    ReserveAreaInsts(counts[21]);
    ReserveAutonomousAreaInsts(counts[22]);
    ReserveButtonInsts(counts[23]);
    ReserveCheckBoxInsts(counts[24]);
    ReserveRadioButtonInsts(counts[25]);
    ReserveGotoFrameActions(counts[26]);
    ReserveContinueActions(counts[27]);
    ReserveStopActions(counts[28]);
    ReservePushPageActions(counts[29]);
    ReservePopPageActions(counts[30]);
    ReserveActionEventHandlers(counts[31]);
    ReserveTimedKeys(counts[32]);
    ReserveActionVectors(counts[33]);
    ReserveTimedKeyVectors(counts[34]);

    unsigned int areaCount;
    *stream >> areaCount;
    inPackage.areas.reserve(areaCount);
    for (i = 0; i < areaCount; ++i) {
        int type;
        *stream >> type;
        Area *area = GetObjectFactory()->CreateArea(type);
        area->Accept(*this);
        inPackage.AddArea(area);
    }

    unsigned int length;
    *stream >> length;
    if (length > 0) {
        char *characters = GetBuffer(length + 1);
        characters[length] = 0;
        stream->Read(characters, length);
        inPackage.SetDefaultMaterial(inPackage.FindMaterial(HashName(characters)));
        ReleaseBuffer();
    }

    LinkVisitor visitor(&inPackage, packages);
    inPackage.Accept(visitor);
    errorCount += visitor.GetErrorCount();

    EnableAreaPool(false);
    EnablePagePool(false);
    EnableButtonAreaPool(false);
    EnableCheckBoxAreaPool(false);
    EnableCursorPool(false);
    EnableChildPool(false);
    EnableWidgetPool(false);
    EnableCheckButtonPool(false);
    EnableRadioButtonPool(false);
    EnablePositionKeyframePool(false);
    EnableRectKeyframePool(false);
    EnableTextKeyframePool(false);
    EnableImageKeyframePool(false);
    EnableRectShapeKeyframePool(false);
    EnableImagePool(false);
    EnableTextPool(false);
    EnableRectShapePool(false);
    EnableEditBoxPool(false);
    EnableListPool(false);
    EnableSliderPool(false);
    EnablePlaceholderPool(false);
    EnableAreaInstPool(false);
    EnableAutonomousAreaInstPool(false);
    EnableButtonInstPool(false);
    EnableCheckBoxInstPool(false);
    EnableRadioButtonInstPool(false);
    EnableGotoFrameActionPool(false);
    EnableContinueActionPool(false);
    EnableStopActionPool(false);
    EnablePushPageActionPool(false);
    EnablePopPageActionPool(false);
    EnableActionEventHandlerPool(false);
    EnableTimedKeyPool(false);
    EnableActionVectorPool(false);
    EnableTimedKeyVectorPool(false);
}

} // namespace magma
