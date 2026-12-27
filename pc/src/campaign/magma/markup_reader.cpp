// markup_reader.cpp -- reads a package from its markup file
#include "markup_reader.h"
#include "link_visitor.h"
#include "lookups.h"
#include "manager.h"
#include "text_helpers.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace magma {

// The newest version of the file format that this reader knows.
static const float NewestVersion = 5.9f;

// MarkupReader::GetPackage
Package *MarkupReader::GetPackage() const
{
    return package;
}

// MarkupReader::AddError
void MarkupReader::AddError()
{
    ++errorCount;
}

// MarkupReader::VisitPage
void MarkupReader::VisitPage(Page &page)
{
    VisitArea(page);
    LinkNeighbors(&page);
    LinkSliders(&page);
}

// MarkupReader::VisitAutonomousAreaInst
void MarkupReader::VisitAutonomousAreaInst(AutonomousAreaInst &instance)
{
    VisitAreaInst(instance);
}

// MarkupReader::VisitButtonInst
void MarkupReader::VisitButtonInst(ButtonInst &instance)
{
    VisitAutonomousAreaInst(instance);
}

// MarkupReader::VisitCheckBoxInst
void MarkupReader::VisitCheckBoxInst(CheckBoxInst &instance)
{
    VisitButtonInst(instance);
}

// MarkupReader::VisitRadioButtonInst
void MarkupReader::VisitRadioButtonInst(RadioButtonInst &instance)
{
    VisitCheckBoxInst(instance);
}

// MarkupReader::VisitCheckButton
void MarkupReader::VisitCheckButton(CheckButton &button)
{
    VisitWidget(button);
}

// MarkupReader::VisitRadioButton
void MarkupReader::VisitRadioButton(RadioButton &button)
{
    VisitCheckButton(button);
}

// MarkupReader::VisitContinueAction
void MarkupReader::VisitContinueAction(ContinueAction &action)
{
    if (document.FindChildElem("AREALINK")) {
        document.IntoElem();
        action.GetLink().Accept(*this);
        document.OutOfElem();
    }
}

// MarkupReader::VisitStopAction
void MarkupReader::VisitStopAction(StopAction &action)
{
    if (document.FindChildElem("AREALINK")) {
        document.IntoElem();
        action.GetLink().Accept(*this);
        document.OutOfElem();
    }
}

// MarkupReader::VisitArea
void MarkupReader::VisitArea(Area &area)
{
    if (document.FindChildElem("ID")) {
        unsigned int id;
        sscanf(document.GetChildData().c_str(), "%u", &id);
        area.SetId(Id(id));
    }
    if (document.FindChildElem("FRAMERATE"))
        area.SetMillisecondsPerFrame(1000 / atol(document.GetChildData().c_str()));
    if (document.FindChildElem("CURRENTFRAME"))
        area.SetFrame(atol(document.GetChildData().c_str()));
    if (document.FindChildElem("CHILDREN")) {
        document.IntoElem();
        if (document.FindChildElem("COUNT")) {
            int count;
            sscanf(document.GetChildData().c_str(), "%d", &count);
            area.ReserveChildren(count);
        }
        while (document.FindChildElem()) {
            int type = FindName(2, document.GetChildTagName().c_str());
            Child *child = GetObjectFactory()->CreateChild(type);
            document.IntoElem();
            child->Accept(*this);
            document.OutOfElem();
            area.AddChild(child);
        }
        area.SetTime(0, false);
        document.OutOfElem();
    }
}

// MarkupReader::VisitRectShape
void MarkupReader::VisitRectShape(RectShape &shape)
{
    if (document.FindChildElem("ISOUTLINED"))
        shape.SetHasOutline(atol(document.GetChildData().c_str()) != 0);
    if (document.FindChildElem("ISFILLED"))
        shape.SetHasFill(atol(document.GetChildData().c_str()) != 0);
}

// MarkupReader::VisitList
void MarkupReader::VisitList(List &list)
{
    if (document.FindChildElem("VERTICALSPACING"))
        list.SetSpacing(atol(document.GetChildData().c_str()));
    if (document.FindChildElem("WRAPAROUND")) {
        int wraps = atol(document.GetChildData().c_str());
        list.SetWraps(wraps == 1);
    }
    if (document.FindChildElem("BUTTONCOUNT"))
        list.SetLineLimit(atol(document.GetChildData().c_str()));
    if (document.FindChildElem("HEADERFOOTERPOS"))
        list.SetOrientation(FindName(9, document.GetChildData().c_str()));
    if (document.FindChildElem("SLIDERLINK")) {
        unsigned int id;
        sscanf(document.GetChildData().c_str(), "%u", &id);
        list.SetSliderId(id);
    }
    if (document.FindChildElem("ITEMLINK")) {
        document.IntoElem();
        list.GetLineLink().Accept(*this);
        document.OutOfElem();
    }
    if (document.FindChildElem("HEADERLINK")) {
        document.IntoElem();
        list.GetUpLink().Accept(*this);
        document.OutOfElem();
    }
    if (document.FindChildElem("FOOTERLINK")) {
        document.IntoElem();
        list.GetDownLink().Accept(*this);
        document.OutOfElem();
    }
}

// MarkupReader::VisitEditBox
void MarkupReader::VisitEditBox(EditBox &editBox)
{
    if (document.FindChildElem("LIMIT"))
        editBox.SetLimit(atol(document.GetChildData().c_str()));
    if (document.FindChildElem("PASSWORD"))
        editBox.SetMask(Widen(document.GetChildData().c_str()).c_str()[0]);
    if (document.FindChildElem("FIELDLINK")) {
        document.IntoElem();
        editBox.GetBackground().Accept(*this);
        document.OutOfElem();
    }
    if (document.FindChildElem("CURSORLINK")) {
        document.IntoElem();
        editBox.GetCaret().Accept(*this);
        document.OutOfElem();
    }
}

// MarkupReader::VisitSlider
void MarkupReader::VisitSlider(Slider &slider)
{
    int rangeMin = Slider::DefaultRangeMin;
    int rangeMax = Slider::DefaultRangeMax;
    if (document.FindChildElem("RANGEMIN"))
        rangeMin = atol(document.GetChildData().c_str());
    if (document.FindChildElem("RANGEMAX"))
        rangeMax = atol(document.GetChildData().c_str());
    slider.SetRange(rangeMin, rangeMax);
    if (document.FindChildElem("MARGIN"))
        slider.SetMargin(atol(document.GetChildData().c_str()));
    if (document.FindChildElem("ORIENTATION"))
        slider.SetOrientation(FindName(10, document.GetChildData().c_str()));
    if (document.FindChildElem("ORDER"))
        slider.SetOrder(FindName(11, document.GetChildData().c_str()));
    else if (version < 5.2f)
        slider.SetOrder(1);
    if (document.FindChildElem("SNAPPING"))
        slider.SetSnapping(atol(document.GetChildData().c_str()) != 0);
    if (document.FindChildElem("HEADERLINK")) {
        document.IntoElem();
        slider.GetHeader().Accept(*this);
        document.OutOfElem();
    }
    if (document.FindChildElem("FOOTERLINK")) {
        document.IntoElem();
        slider.GetFooter().Accept(*this);
        document.OutOfElem();
    }
    if (document.FindChildElem("KNOBLINK") || document.FindChildElem("HANDLELINK")) {
        document.IntoElem();
        slider.GetKnob().Accept(*this);
        document.OutOfElem();
    }
    if (document.FindChildElem("TRACKLINK") || document.FindChildElem("SURFACELINK")) {
        document.IntoElem();
        slider.GetHandle().Accept(*this);
        document.OutOfElem();
    }
}

// MarkupReader::VisitButtonArea
void MarkupReader::VisitButtonArea(ButtonArea &area)
{
    VisitArea(area);
    if (document.FindChildElem("TIMINGS") || document.FindChildElem("STATES")) {
        document.IntoElem();
        for (int i = 0; i < 5; ++i) {
            if (document.FindChildElem(GetName(5, i)))
                area.stateFrames[i] = atol(document.GetChildData().c_str());
        }
        document.OutOfElem();
    }
}

// MarkupReader::VisitCheckBoxArea
void MarkupReader::VisitCheckBoxArea(CheckBoxArea &area)
{
    VisitArea(area);
    if (document.FindChildElem("TIMINGS")) {
        document.IntoElem();
        for (int i = 0; i < 10; ++i) {
            if (document.FindChildElem(GetName(6, i)))
                area.stateFrames[i] = atol(document.GetChildData().c_str());
        }
        document.OutOfElem();
    }
}

// MarkupReader::VisitCursor
void MarkupReader::VisitCursor(Cursor &cursor)
{
    VisitArea(cursor);
    document.FindChildElem("HOTSPOT");
    Point position;
    sscanf(document.GetChildData().c_str(), "%hd %hd", &position.x, &position.y);
    cursor.SetHotSpot(position);
}

// MarkupReader::VisitWidget
void MarkupReader::VisitWidget(Widget &widget)
{
    VisitChild(widget);
    document.FindChildElem("NEIGHBORS");
    document.IntoElem();
    for (int i = 0; i < DIRECTION_Count; ++i) {
        if (document.FindChildElem(GetName(4, i))) {
            if (version >= 5.1f) {
                unsigned int id;
                sscanf(document.GetChildData().c_str(), "%u", &id);
                widget.SetNeighborId(i, Id(id));
            } else {
                widget.SetNeighborId(i, HashName(document.GetChildData().c_str()));
            }
        }
    }
    document.OutOfElem();
    if (document.FindChildElem("DEFAULT"))
        widget.SetDefault(atol(document.GetChildData().c_str()) != 0);
    if (document.FindChildElem("EVENTHANDLERS")) {
        document.IntoElem();
        while (document.FindChildElem()) {
            int type = FindName(17, document.GetChildTagName().c_str());
            WidgetHandler *handler = GetObjectFactory()->CreateHandler(type);
            document.IntoElem();
            handler->Accept(*this);
            document.OutOfElem();
            widget.PushHandler(handler);
        }
        document.OutOfElem();
    }
}

// MarkupReader::VisitTimedKey
void MarkupReader::VisitTimedKey(TimedKey &key)
{
    if (document.FindChildElem("IDX"))
        key.SetFrame(atol(document.GetChildData().c_str()));
    if (document.FindChildElem("INTERPOLATION"))
        key.SetInterpolation(FindName(1, document.GetChildData().c_str()));
    key.value->Accept(*this);
    if (document.FindChildElem("ACTIONS")) {
        document.IntoElem();
        if (document.FindChildElem("COUNT")) {
            int count;
            sscanf(document.GetChildData().c_str(), "%d", &count);
            key.ReserveActions(count);
        }
        while (document.FindChildElem()) {
            int type = FindName(7, document.GetChildTagName().c_str());
            Action *action = GetObjectFactory()->CreateAction(type);
            document.IntoElem();
            action->Accept(*this);
            document.OutOfElem();
            key.AddAction(action);
        }
        document.OutOfElem();
    }
}

// MarkupReader::VisitKeyframe
void MarkupReader::VisitKeyframe(Keyframe &keyframe)
{
    if (document.FindChildElem("STATECOLOR")) {
        int blue, green, red, alpha;
        sscanf(document.GetChildData().c_str(), "%d %d %d %d", &blue, &green, &red, &alpha);
        keyframe.SetStateColor(Color(blue, green, red, alpha));
    }
}

// MarkupReader::VisitPositionKeyframe
void MarkupReader::VisitPositionKeyframe(PositionKeyframe &keyframe)
{
    if (version >= 5.2f)
        VisitKeyframe(keyframe);
    if (document.FindChildElem("POSITION")) {
        int x, y;
        sscanf(document.GetChildData().c_str(), "%d %d", &x, &y);
        keyframe.position.x = x;
        keyframe.position.y = y;
    }
    if (version < 5.2f)
        VisitKeyframe(keyframe);
}

// MarkupReader::VisitRectKeyframe
void MarkupReader::VisitRectKeyframe(RectKeyframe &keyframe)
{
    if (version >= 5.2f)
        VisitKeyframe(keyframe);
    if (document.FindChildElem("LEFT"))
        keyframe.region.left = atol(document.GetChildData().c_str());
    if (document.FindChildElem("RIGHT"))
        keyframe.region.right = atol(document.GetChildData().c_str());
    if (document.FindChildElem("TOP"))
        keyframe.region.top = atol(document.GetChildData().c_str());
    if (document.FindChildElem("BOTTOM"))
        keyframe.region.bottom = atol(document.GetChildData().c_str());
    if (version < 5.2f)
        VisitKeyframe(keyframe);
}

// MarkupReader::VisitImageKeyframe
void MarkupReader::VisitImageKeyframe(ImageKeyframe &keyframe)
{
    if (version >= 5.2f)
        VisitRectKeyframe(keyframe);
    if (version >= 5.4f) {
        if (document.FindChildElem("ROTATION"))
            keyframe.SetRotation(atof(document.GetChildData().c_str()));
    }
    if (document.FindChildElem("TILING")) {
        float x, y;
        sscanf(document.GetChildData().c_str(), "%f %f", &x, &y);
        keyframe.SetTilingX(x);
        keyframe.SetTilingY(y);
    }
    if (document.FindChildElem("OFFSET")) {
        float x, y;
        sscanf(document.GetChildData().c_str(), "%f %f", &x, &y);
        keyframe.SetOffsetX(x);
        keyframe.SetOffsetY(y);
    }
    char name[32];
    sprintf(name, "COLOR%d", 1);
    if (document.FindChildElem(name)) {
        if (version >= 5.2f) {
            int blue, green, red, alpha;
            sscanf(document.GetChildData().c_str(), "%d %d %d %d", &blue, &green, &red, &alpha);
            keyframe.SetStateColor(Color(blue, green, red, alpha));
        } else {
            keyframe.SetStateColor(atol(document.GetChildData().c_str()));
        }
    }
    if (version < 5.2f)
        VisitRectKeyframe(keyframe);
}

// MarkupReader::VisitRectShapeKeyframe
void MarkupReader::VisitRectShapeKeyframe(RectShapeKeyframe &keyframe)
{
    VisitRectKeyframe(keyframe);
    if (document.FindChildElem("ROTATION"))
        keyframe.SetRotation(atof(document.GetChildData().c_str()));
    if (document.FindChildElem("OUTLINEWEIGHT"))
        keyframe.SetOutlineWeight(atol(document.GetChildData().c_str()));
    if (document.FindChildElem("OUTLINECOLOR")) {
        int blue, green, red, alpha;
        sscanf(document.GetChildData().c_str(), "%d %d %d %d", &blue, &green, &red, &alpha);
        keyframe.SetFillColor(Color(blue, green, red, alpha));
    }
}

// MarkupReader::VisitTextKeyframe
void MarkupReader::VisitTextKeyframe(TextKeyframe &keyframe)
{
    int blue, green, red, alpha;
    if (version >= 5.2f)
        VisitRectKeyframe(keyframe);
    if (version < 5.5f
        && (document.FindChildElem("TEXTCOLOR") || document.FindChildElem("COLOR"))) {
        sscanf(document.GetChildData().c_str(), "%d %d %d %d", &blue, &green, &red, &alpha);
        keyframe.SetStateColor(Color(blue, green, red, alpha));
    }
    if (document.FindChildElem("HEIGHT")) {
        if (version < 5.6f)
            keyframe.SetHeight(atof(document.GetChildData().c_str()));
        else
            keyframe.SetHeight(atol(document.GetChildData().c_str()));
    }
    if (document.FindChildElem("OFFSETY")) {
        float offsetY;
        sscanf(document.GetChildData().c_str(), "%f", &offsetY);
        keyframe.SetOffsetY(offsetY);
    }
    if (document.FindChildElem("LEADING"))
        keyframe.SetLeading(atol(document.GetChildData().c_str()));
    if (document.FindChildElem("TRACKING"))
        keyframe.SetTracking(atol(document.GetChildData().c_str()));
    if (document.FindChildElem("ABSOFFSETY")) {
        int scrollOffset;
        sscanf(document.GetChildData().c_str(), "%d", &scrollOffset);
        keyframe.SetScrollOffset(scrollOffset);
    }
    if (version < 5.2f)
        VisitRectKeyframe(keyframe);
}

// MarkupReader::VisitMaterial
void MarkupReader::VisitMaterial(Material &material)
{
    if (document.FindChildElem("ID")) {
        unsigned int id;
        sscanf(document.GetChildData().c_str(), "%u", &id);
        material.SetId(Id(id));
    }
    if (document.FindChildElem("STAGE")) {
        document.IntoElem();
        if (!document.FindChildElem("FILE"))
            document.FindChildElem("TGA");
        material.Load(package, directory.c_str(), document.GetChildData().c_str());
        if (document.FindChildElem("REGION")) {
            int left, top, right, bottom;
            sscanf(document.GetChildData().c_str(), "%d %d %d %d", &left, &top, &right, &bottom);
            material.SetRegion(Region(left, right, top, bottom));
        }
        document.OutOfElem();
    }
}

// MarkupReader::VisitGotoFrameAction
void MarkupReader::VisitGotoFrameAction(GotoFrameAction &action)
{
    document.FindChildElem("AREALINK");
    document.IntoElem();
    action.GetLink().Accept(*this);
    document.OutOfElem();
    document.FindChildElem("FRAMEIDX");
    action.SetFrame(atol(document.GetChildData().c_str()));
}

// MarkupReader::VisitPushPageAction
void MarkupReader::VisitPushPageAction(PushPageAction &action)
{
    if (document.FindChildElem("PAGELINK")) {
        document.IntoElem();
        action.GetLink().Accept(*this);
        if (document.FindChildElem("TOPLEVEL"))
            action.SetTopLevel(atol(document.GetChildData().c_str()) != 0);
        document.OutOfElem();
    }
    if (document.FindChildElem("TOPLEVEL"))
        action.SetTopLevel(atol(document.GetChildData().c_str()) != 0);
    if (document.FindChildElem("PRIORITY"))
        action.SetPriority(atol(document.GetChildData().c_str()));
}

// MarkupReader::VisitPopPageAction
void MarkupReader::VisitPopPageAction(PopPageAction &action)
{
    if (document.FindChildElem("MAXPRIORITY"))
        action.SetMaxPriority(atol(document.GetChildData().c_str()));
}

// MarkupReader::VisitActionEventHandler
void MarkupReader::VisitActionEventHandler(ActionEventHandler &handler)
{
    while (document.FindChildElem()) {
        int event = FindName(18, document.GetChildTagName().c_str());
        document.IntoElem();
        if (document.FindChildElem("ACTIONS")) {
            document.IntoElem();
            if (document.FindChildElem("COUNT")) {
                int count;
                sscanf(document.GetChildData().c_str(), "%d", &count);
                handler.ReserveActions(count, event);
            }
            while (document.FindChildElem()) {
                int type = FindName(7, document.GetChildTagName().c_str());
                Action *action = GetObjectFactory()->CreateAction(type);
                document.IntoElem();
                action->Accept(*this);
                document.OutOfElem();
                handler.AddAction(action, event);
            }
            document.OutOfElem();
        }
        document.OutOfElem();
    }
}

// MarkupReader::VisitExternalFont
void MarkupReader::VisitExternalFont(ExternalFont &font)
{
    document.FindChildElem("SIZE");
    int value;
    sscanf(document.GetChildData().c_str(), "%d", &value);
    font.SetSize(value, GlyphMargins());
    document.FindChildElem("OFFSETY");
    sscanf(document.GetChildData().c_str(), "%d", &value);
    font.SetOffsetY(value);
}

// MarkupReader::VisitChild
void MarkupReader::VisitChild(Child &child)
{
    if (document.FindChildElem("ID")) {
        unsigned int id;
        sscanf(document.GetChildData().c_str(), "%u", &id);
        child.SetId(Id(id));
    }
    if (document.FindChildElem("HIDDEN"))
        child.SetVisible(atol(document.GetChildData().c_str()) == 0);
    if (document.FindChildElem("MASKMODE"))
        child.SetMaskMode(FindName(15, document.GetChildData().c_str()));
    if (version >= 5.7f && document.FindChildElem("KEYFRAMESOPT"))
        atol(document.GetChildData().c_str());
    bool constant = false;
    if (version >= 5.7f && document.FindChildElem("APPLYKEYFRAMESOPT"))
        constant = atol(document.GetChildData().c_str()) != 0;
    document.FindChildElem("KEYFRAMES");
    document.IntoElem();
    int count = 0;
    if (document.FindChildElem("COUNT"))
        sscanf(document.GetChildData().c_str(), "%d", &count);
    if (constant) {
        TimedKey key(GetObjectFactory()->CreateKeyframe(child.content->GetType()));
        document.FindChildElem();
        document.IntoElem();
        key.Accept(*this);
        child.content->keyframe->CopyFrom(*key.value);
        child.SetConstant();
        document.OutOfElem();
    } else {
        child.ReserveKeys(count);
        while (document.FindChildElem()) {
            TimedKey *key = new TimedKey(GetObjectFactory()->CreateKeyframe(child.content->GetType()));
            document.IntoElem();
            key->Accept(*this);
            document.OutOfElem();
            child.AddKey(key);
        }
    }
    document.OutOfElem();
    if (version <= 5.6f && document.FindChildElem("KEYFRAMESOPT"))
        atol(document.GetChildData().c_str());
    child.content->Accept(*this);
}

// MarkupReader::SetErrorText
void MarkupReader::SetErrorText(const String &value)
{
    errorText = value;
}

// MarkupReader::VisitText
void MarkupReader::VisitText(Text &text)
{
    if (document.FindChildElem("FONTLINK")) {
        document.IntoElem();
        document.FindChildElem("NAME");
        String fontName(document.GetChildData().c_str());
        String packageName;
        if (document.FindChildElem("PACKAGE"))
            packageName = document.GetChildData().c_str();
        else
            packageName = package->name;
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
        document.OutOfElem();
    } else if (document.FindChildElem("FONT")) {
        Font *font = package->GetFont(document.GetChildData().c_str());
        text.SetFont(font);
    }
    if (document.FindChildElem("ALIGNMENT"))
        text.SetAlignment(FindName(3, document.GetChildData().c_str()));
    if (document.FindChildElem("BOLD"))
        text.SetBold(atol(document.GetChildData().c_str()) != 0);
    if (document.FindChildElem("ITALICS"))
        text.SetItalics(atol(document.GetChildData().c_str()) != 0);
    if (document.FindChildElem("UNDERLINED"))
        text.SetUnderlined(atol(document.GetChildData().c_str()) != 0);
    if (document.FindChildElem("WRAPPING") || document.FindChildElem("WRAP"))
        text.SetWrapping(atol(document.GetChildData().c_str()) != 0);
    if (document.FindChildElem("CLIPPING"))
        text.SetClipping(atol(document.GetChildData().c_str()) != 0);
    if (document.FindChildElem("ELLIPSIS"))
        text.SetEllipsis(atol(document.GetChildData().c_str()) != 0);
    if (document.FindChildElem("AUTOSIZED"))
        text.SetAutoSized(atol(document.GetChildData().c_str()) != 0);
    if (document.FindChildElem("STRING"))
        text.SetText(Widen(document.GetChildData().c_str()));
    if (document.FindChildElem("SLIDERLINK")) {
        unsigned int id;
        sscanf(document.GetChildData().c_str(), "%u", &id);
        text.SetSliderId(id);
    }
}

// MarkupReader::VisitImage
void MarkupReader::VisitImage(Image &image)
{
    if (document.FindChildElem("MATERIALLINK")) {
        Id materialId(0);
        document.IntoElem();
        if (version >= 5.0f) {
            document.FindChildElem("MATERIAL");
            unsigned int id;
            sscanf(document.GetChildData().c_str(), "%u", &id);
            materialId = Id(id);
        }
        String packageName;
        if (document.FindChildElem("PACKAGE"))
            packageName = document.GetChildData().c_str();
        else
            packageName = package->name;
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
        document.OutOfElem();
    } else if (document.FindChildElem("MATERIAL")) {
        Material *material = package->FindMaterial(document.GetChildData().c_str());
        image.SetMaterial(material);
    }
    if (document.FindChildElem("BLENDINGMODE"))
        image.SetBlending(FindName(13, document.GetChildData().c_str()));
    int addressingU = Image::DefaultAddressing;
    int addressingV = Image::DefaultAddressing;
    if (document.FindChildElem("ADDRESSINGMODEU"))
        addressingU = FindName(14, document.GetChildData().c_str());
    if (document.FindChildElem("ADDRESSINGMODEV"))
        addressingV = FindName(14, document.GetChildData().c_str());
    image.SetAddressing(addressingU, addressingV);
}

// MarkupReader::VisitAreaInst
void MarkupReader::VisitAreaInst(AreaInst &instance)
{
    if (document.FindChildElem("LABEL"))
        instance.SetDefaultText(Widen(document.GetChildData().c_str()));
    if (document.FindChildElem("MATERIALLINK")) {
        Id materialId(0);
        document.IntoElem();
        if (version >= 5.0f) {
            document.FindChildElem("MATERIAL");
            unsigned int id;
            sscanf(document.GetChildData().c_str(), "%u", &id);
            materialId = Id(id);
        }
        String packageName;
        if (document.FindChildElem("PACKAGE"))
            packageName = document.GetChildData().c_str();
        else
            packageName = package->name;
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
        document.OutOfElem();
    } else if (document.FindChildElem("MATERIAL")) {
        Material *material = package->FindMaterial(document.GetChildData().c_str());
        instance.SetDefaultMaterial(material);
    }
    if (document.FindChildElem("TIMING")) {
        int timing = FindName(12, document.GetChildData().c_str());
        instance.GetLink().SetTiming(timing);
    } else if (document.FindChildElem("SYNCHRONIZED")) {
        instance.GetLink().SetTiming(atol(document.GetChildData().c_str()) != 0 ? 2 : 0);
    }
    if (document.FindChildElem("LINK")) {
        document.IntoElem();
        instance.GetLink().Accept(*this);
        document.OutOfElem();
    }
}

// MarkupReader::VisitAreaLink
void MarkupReader::VisitAreaLink(AreaLink &link)
{
    if (document.FindChildElem("TIMING")) {
        int timing = FindName(12, document.GetChildData().c_str());
        link.SetTiming(timing);
    }
    if (document.FindChildElem("PACKAGE"))
        link.GetNames()->packageName = document.GetChildData().c_str();
    else
        link.GetNames()->packageName = package->name;
    if (document.FindChildElem("AREA") && version >= 5.0f) {
        unsigned int id;
        sscanf(document.GetChildData().c_str(), "%u", &id);
        link.GetNames()->areaId = Id(id);
    }
}

// MarkupReader::Load
bool MarkupReader::Load(const char *fileName)
{
    FileAccess *access = GetHost()->CreateFileAccess();
    String path = directory;
    if (fileName[0] != '\\')
        path += "\\";
    path += fileName;
    if (!access->Open(path.c_str()))
        return false;
    int size = access->GetSize();
    char *text = (char *)Malloc(size + 1, 0);
    if (!text) {
        access->Close();
        return false;
    }
    access->Read(text, size);
    access->Close();
    delete access;
    text[size] = 0;
    bool valid = document.SetDoc(text);
    Free(text);
    return valid;
}

// MarkupReader::VisitPackage
void MarkupReader::VisitPackage(Package &inPackage)
{
    errorText.erase();
    package = &inPackage;
    errorCount = 0;
    document.FindElem();
    document.FindChildElem("NAME");
    inPackage.name = String(document.GetChildData().c_str());
    document.FindChildElem("VERSION");
    sscanf(document.GetChildData().c_str(), "%f", &version);
    if (version > NewestVersion) {
        errorText = String("This package was saved using a more recent version of Magma. It can't be loaded.");
        return;
    }
    if (document.FindChildElem("PAGESIZE")) {
        short width, height;
        sscanf(document.GetChildData().c_str(), "%hd %hd", &width, &height);
        inPackage.SetPageSize(width, height);
    }
    if (document.FindChildElem("MATERIALS")) {
        document.IntoElem();
        if (document.FindChildElem("COUNT")) {
            int count;
            sscanf(document.GetChildData().c_str(), "%d", &count);
            inPackage.materials.reserve(count);
        }
        while (document.FindChildElem()) {
            document.IntoElem();
            Material *material = GetObjectFactory()->CreateMaterial();
            material->Accept(*this);
            inPackage.materials.push_back(material);
            document.OutOfElem();
        }
        document.OutOfElem();
    }

    String fontDirectory = directory + "\\Fonts\\";
    if (document.FindChildElem("FONTSUBST")) {
        document.IntoElem();
        while (document.FindChildElem()) {
            int type = FindName(8, document.GetChildTagName().c_str());
            document.IntoElem();
            document.FindChildElem("NAME");
            Font *font = GetFontManager()->CreateFont(type);
            if (font) {
                font->Load(fontDirectory.c_str(), document.GetChildData().c_str(), &inPackage);
                font->Accept(*this);
                document.FindChildElem("REPLACES");
                inPackage.AddFontSubstitute(document.GetChildData().c_str(), font);
            }
            document.OutOfElem();
        }
        document.OutOfElem();
    }
    if (document.FindChildElem("FONTS")) {
        GetFontManager()->SetDirectory(fontDirectory);
        document.IntoElem();
        if (version <= 4.0f) {
            while (document.FindChildElem()) {
                FontReference font = GetFontManager()->GetFont(document.GetChildData().c_str(), 0,
                                                               &inPackage);
                if (font.object)
                    inPackage.fonts.push_back(font);
            }
        } else {
            while (document.FindChildElem()) {
                int type = FindName(8, document.GetChildTagName().c_str());
                document.IntoElem();
                document.FindChildElem("NAME");
                if (!inPackage.FindFontSubstitute(document.GetChildData().c_str())) {
                    FontReference font =
                        GetFontManager()->GetFont(document.GetChildData().c_str(), type,
                                                  &inPackage);
                    if (font.object) {
                        font.object->Accept(*this);
                        inPackage.fonts.push_back(font);
                    }
                }
                document.OutOfElem();
            }
        }
        document.OutOfElem();
    }
    if (document.FindChildElem("CHILDREN")) {
        document.IntoElem();
        if (document.FindChildElem("COUNT")) {
            int count;
            sscanf(document.GetChildData().c_str(), "%d", &count);
            inPackage.areas.reserve(count);
        }
        while (document.FindChildElem()) {
            int type = FindName(0, document.GetChildTagName().c_str());
            Area *area = GetObjectFactory()->CreateArea(type);
            document.IntoElem();
            area->Accept(*this);
            document.OutOfElem();
            inPackage.AddArea(area);
        }
        document.OutOfElem();
    }
    if (document.FindChildElem("LASTACTIVEAREA") && version >= 5.0f) {
        unsigned int id;
        sscanf(document.GetChildData().c_str(), "%u", &id);
        lastActiveArea = inPackage.FindArea(id);
    }
    if (document.FindChildElem("DEFAULTMATERIAL")) {
        Material *material = inPackage.FindMaterial(document.GetChildData().c_str());
        inPackage.SetDefaultMaterial(material);
    }

    LinkVisitor visitor(&inPackage, packages);
    inPackage.Accept(visitor);
    errorCount += visitor.GetErrorCount();
}

// MarkupReader::MarkupReader
MarkupReader::MarkupReader(Package *inPackage, const char *inDirectory,
                           const PackageList &inPackages)
    : lastActiveArea(0), package(inPackage), version(NewestVersion), packages(inPackages),
        errorCount(0)
{
    directory = inDirectory;
}

} // namespace magma
