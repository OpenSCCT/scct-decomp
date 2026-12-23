// package_reader.cpp -- reads a Magma package from its .mgm file
#include <stdio.h>
#include <stdlib.h>
#include "heap.h"
#include "../ubi/markup.h"
#include "link_visitor.h"
#include "reader.h"
#include "inlines.h"

// MgmFileReader::VisitPage
void MgmFileReader::VisitPage(MgmPage &Page)
{
    VisitArea(Page);
    LinkNeighbors(&Page);
}

// MgmFileReader::VisitCheckButton
void MgmFileReader::VisitCheckButton(MgmCheckButton &Button)
{
    VisitWidget(Button);
}

// MgmFileReader::VisitContinueAction
void MgmFileReader::VisitContinueAction(MgmContinueAction &Action)
{
    if (Document.FindChildElem("AREALINK")) {
        Document.IntoElem();
        Action.Link.Accept(*this);
        Document.OutOfElem();
    }
}

// MgmFileReader::VisitText
void MgmFileReader::VisitText(MgmText &Text)
{
    if (Document.FindChildElem("FONTLINK")) {
        Document.IntoElem();
        Document.FindChildElem("NAME");
        MagmaString FontName = Document.GetChildData();
        Document.FindChildElem("PACKAGE");
        MagmaString PackageName = Document.GetChildData();
        MgmPackage *FontPackage;
        if (_stricmp(PackageName.c_str(), Package->Name.c_str()) == 0)
            FontPackage = Package;
        else
            FontPackage = FindMgmPackage(Packages, PackageName.c_str());
        MgmFontBase *Font = 0;
        if (FontPackage)
            Font = FontPackage->FindFont(FontName.c_str());
        if (!Font)
            NumErrors++;
        Text.Font = Font;
        Document.OutOfElem();
    } else if (Document.FindChildElem("FONT")) {
        MgmFontBase *Font = Package->FindFont(Document.GetChildData().c_str());
        Text.Font = Font;
    }
    if (Document.FindChildElem("ALIGNMENT"))
        Text.Alignment = FindMgmNameIndex(MGMNAMES_Alignment, Document.GetChildData().c_str());
    if (Document.FindChildElem("BOLD"))
        Text.SetBold(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("ITALICS"))
        Text.SetItalics(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("UNDERLINED"))
        Text.SetUnderlined(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("WRAPPING") || Document.FindChildElem("WRAP"))
        Text.SetWrapping(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("CLIPPING"))
        Text.SetClipping(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("ELLIPSIS"))
        Text.SetEllipsis(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("AUTOSIZED"))
        Text.SetAutoSized(atoi(Document.GetChildData().c_str()) != 0);
    Text.SetText(GetMgmObjectFactory()->CreateText(MgmWiden(Area->Name.c_str()).c_str(),
        MgmWiden(Child->Name.c_str()).c_str()));
    Text.bNamedText = true;
}

// MgmFileReader::VisitImage
void MgmFileReader::VisitImage(MgmImage &Image)
{
    if (Document.FindChildElem("MATERIALLINK")) {
        MgmId Id;
        Document.IntoElem();
        if (Version >= 5.0f) {
            DWORD Value;
            Document.FindChildElem("MATERIAL");
            sscanf(Document.GetChildData().c_str(), "%u", &Value);
            Id = Value;
        }
        Document.FindChildElem("PACKAGE");
        MagmaString PackageName = Document.GetChildData();
        MgmPackage *MaterialPackage;
        if (_stricmp(PackageName.c_str(), Package->Name.c_str()) == 0)
            MaterialPackage = Package;
        else
            MaterialPackage = FindMgmPackage(Packages, PackageName.c_str());
        MgmMaterial *Material = 0;
        if (MaterialPackage)
            Material = MaterialPackage->FindMaterial(Id);
        if (!Material)
            NumErrors++;
        Image.Material = Material;
        Document.OutOfElem();
    } else if (Document.FindChildElem("MATERIAL")) {
        MgmMaterial *Material = Package->FindNamedMaterial(Document.GetChildData().c_str());
        Image.Material = Material;
    }
    if (Document.FindChildElem("BLENDINGMODE"))
        Image.Blending = FindMgmNameIndex(MGMNAMES_Blending, Document.GetChildData().c_str());
}

// MgmFileReader::VisitList
void MgmFileReader::VisitList(MgmList &List)
{
    if (Document.FindChildElem("BUTTONCOUNT"))
        List.VisibleCount = atoi(Document.GetChildData().c_str());
    if (Document.FindChildElem("HEADERFOOTERPOS")) {
        List.Orientation =
            FindMgmNameIndex(MGMNAMES_HeaderFooter, Document.GetChildData().c_str());
    }
    Document.FindChildElem("ITEMLINK");
    Document.IntoElem();
    List.Item.Accept(*this);
    Document.OutOfElem();
    Document.FindChildElem("HEADERLINK");
    Document.IntoElem();
    List.Up.Accept(*this);
    Document.OutOfElem();
    Document.FindChildElem("FOOTERLINK");
    Document.IntoElem();
    List.Down.Accept(*this);
    Document.OutOfElem();
}

// MgmFileReader::VisitTextEntry
void MgmFileReader::VisitTextEntry(MgmTextEntry &Entry)
{
    if (Document.FindChildElem("LIMIT"))
        Entry.Limit = atoi(Document.GetChildData().c_str());
    Document.FindChildElem("FIELDLINK");
    Document.IntoElem();
    Entry.Background.Accept(*this);
    Document.OutOfElem();
    Document.FindChildElem("CURSORLINK");
    Document.IntoElem();
    Entry.Caret.Accept(*this);
    Document.OutOfElem();
}

// MgmFileReader::VisitSlider
void MgmFileReader::VisitSlider(MgmSlider &Slider)
{
    Document.FindChildElem("RANGEMIN");
    INT Min = atoi(Document.GetChildData().c_str());
    Document.FindChildElem("RANGEMAX");
    INT Max = atoi(Document.GetChildData().c_str());
    Slider.SetRange(Min, Max);
    Document.FindChildElem("MARGIN");
    Slider.Margin = atoi(Document.GetChildData().c_str());
    Document.FindChildElem("ORIENTATION");
    Slider.Orientation =
        FindMgmNameIndex(MGMNAMES_Orientation, Document.GetChildData().c_str());
    if (Document.FindChildElem("ORDER"))
        Slider.Order = FindMgmNameIndex(MGMNAMES_Order, Document.GetChildData().c_str());
    else
        Slider.Order = 1;
    if (Document.FindChildElem("SNAPPING"))
        Slider.SetSnapping(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("HEADERLINK")) {
        Document.IntoElem();
        Slider.Header.Accept(*this);
        Document.OutOfElem();
    }
    if (Document.FindChildElem("FOOTERLINK")) {
        Document.IntoElem();
        Slider.Footer.Accept(*this);
        Document.OutOfElem();
    }
    if (Document.FindChildElem("KNOBLINK") || Document.FindChildElem("HANDLELINK")) {
        Document.IntoElem();
        Slider.Knob.Accept(*this);
        Document.OutOfElem();
    }
    if (Document.FindChildElem("TRACKLINK") || Document.FindChildElem("SURFACELINK")) {
        Document.IntoElem();
        Slider.Handle.Accept(*this);
        Document.OutOfElem();
    }
}

// MgmFileReader::VisitStateArea
void MgmFileReader::VisitStateArea(MgmStateArea &InArea)
{
    VisitArea(InArea);
    if (!Document.FindChildElem("TIMINGS"))
        Document.FindChildElem("STATES");
    Document.IntoElem();
    for (INT i = 0; i < 5; i++) {
        if (Document.FindChildElem(GetMgmName(MGMNAMES_State, i)))
            InArea.StateFrames[i] = atoi(Document.GetChildData().c_str());
    }
    Document.OutOfElem();
}

// MgmFileReader::VisitToggleArea
void MgmFileReader::VisitToggleArea(MgmToggleArea &InArea)
{
    VisitArea(InArea);
    Document.FindChildElem("TIMINGS");
    Document.IntoElem();
    for (INT i = 0; i < 10; i++) {
        if (Document.FindChildElem(GetMgmName(MGMNAMES_ToggleState, i)))
            InArea.StateFrames[i] = atoi(Document.GetChildData().c_str());
    }
    Document.OutOfElem();
}

// MgmFileReader::VisitCursor
void MgmFileReader::VisitCursor(MgmCursor &Cursor)
{
    VisitArea(Cursor);
    Document.FindChildElem("HOTSPOT");
    MgmPoint HotSpot;
    sscanf(Document.GetChildData().c_str(), "%hd %hd", &HotSpot.X, &HotSpot.Y);
    Cursor.SetHotSpot(HotSpot);
}

// MgmFileReader::VisitAreaContent
void MgmFileReader::VisitAreaContent(MgmAreaContent &Content)
{
    if (Document.FindChildElem("LABEL")) {
        Content.SetDefaultText(GetMgmObjectFactory()->CreateText(
            MgmWiden(Area->Name.c_str()).c_str(), MgmWiden(Child->Name.c_str()).c_str()));
        Content.bNamedText = true;
    }
    if (Document.FindChildElem("MATERIALLINK")) {
        MgmId Id;
        Document.IntoElem();
        if (Version >= 5.0f) {
            DWORD Value;
            Document.FindChildElem("MATERIAL");
            sscanf(Document.GetChildData().c_str(), "%u", &Value);
            Id = Value;
        }
        Document.FindChildElem("PACKAGE");
        MagmaString PackageName = Document.GetChildData();
        MgmPackage *MaterialPackage;
        if (_stricmp(PackageName.c_str(), Package->Name.c_str()) == 0)
            MaterialPackage = Package;
        else
            MaterialPackage = FindMgmPackage(Packages, PackageName.c_str());
        MgmMaterial *Material = 0;
        if (MaterialPackage)
            Material = MaterialPackage->FindMaterial(Id);
        if (!Material)
            NumErrors++;
        Content.DefaultMaterial = Material;
        Document.OutOfElem();
    } else if (Document.FindChildElem("MATERIAL")) {
        MgmMaterial *Material = Package->FindNamedMaterial(Document.GetChildData().c_str());
        Content.DefaultMaterial = Material;
    }
    if (Document.FindChildElem("TIMING")) {
        INT Timing = FindMgmNameIndex(MGMNAMES_Timing, Document.GetChildData().c_str());
        Content.Link.SetTiming(Timing);
    } else if (Document.FindChildElem("SYNCHRONIZED")) {
        Content.Link.SetTiming(atoi(Document.GetChildData().c_str()) != 0 ? MGMTIMING_Synchronized : MGMTIMING_None);
    }
    Document.FindChildElem("LINK");
    Document.IntoElem();
    Content.Link.Accept(*this);
    Document.OutOfElem();
}

// MgmFileReader::VisitKeyframe
void MgmFileReader::VisitKeyframe(MgmKeyframe &Keyframe)
{
    if (Document.FindChildElem("ROTATION"))
        Keyframe.SetRotation((FLOAT)atof(Document.GetChildData().c_str()));
    if (Document.FindChildElem("STATECOLOR")) {
        INT Fourth, Third, Second, First;
        sscanf(Document.GetChildData().c_str(), "%d %d %d %d", &First, &Second, &Third, &Fourth);
        Keyframe.StateColor = MgmColor(Fourth, Third, Second, First);
    }
}

// MgmFileReader::VisitPositionKeyframe
void MgmFileReader::VisitPositionKeyframe(MgmPositionKeyframe &Keyframe)
{
    INT X, Y;
    Document.FindChildElem("POSITION");
    sscanf(Document.GetChildData().c_str(), "%d %d", &X, &Y);
    Keyframe.Position.X = X;
    Keyframe.Position.Y = Y;
    VisitKeyframe(Keyframe);
}

// MgmFileReader::VisitRectKeyframe
void MgmFileReader::VisitRectKeyframe(MgmRectKeyframe &Keyframe)
{
    Document.FindChildElem("LEFT");
    Keyframe.Region.Left = atoi(Document.GetChildData().c_str());
    Document.FindChildElem("RIGHT");
    Keyframe.Region.Right = atoi(Document.GetChildData().c_str());
    Document.FindChildElem("TOP");
    Keyframe.Region.Top = atoi(Document.GetChildData().c_str());
    Document.FindChildElem("BOTTOM");
    Keyframe.Region.Bottom = atoi(Document.GetChildData().c_str());
    VisitKeyframe(Keyframe);
}

// MgmFileReader::VisitImageKeyframe
void MgmFileReader::VisitImageKeyframe(MgmImageKeyframe &Keyframe)
{
    if (Document.FindChildElem("ROTATIONCENTER")) {
        INT X, Y;
        sscanf(Document.GetChildData().c_str(), "%d %d", &X, &Y);
        Keyframe.SetRotationCenter(X, Y);
    }
    if (Document.FindChildElem("TILING")) {
        FLOAT X, Y;
        sscanf(Document.GetChildData().c_str(), "%f %f", &X, &Y);
        Keyframe.Tiling.X = X;
        Keyframe.Tiling.Y = Y;
    }
    if (Document.FindChildElem("OFFSET")) {
        FLOAT X, Y;
        sscanf(Document.GetChildData().c_str(), "%f %f", &X, &Y);
        Keyframe.Offset.X = X;
        Keyframe.Offset.Y = Y;
    }
    for (INT i = 0; i < 4; i++) {
        char Name[32];
        sprintf(Name, "COLOR%d", i + 1);
        if (Document.FindChildElem(Name))
            Keyframe.Color[i] = atoi(Document.GetChildData().c_str());
    }
    VisitRectKeyframe(Keyframe);
}

// MgmFileReader::VisitTextKeyframe
void MgmFileReader::VisitTextKeyframe(MgmTextKeyframe &Keyframe)
{
    INT Fourth, Third, Second, First;
    if (!Document.FindChildElem("TEXTCOLOR"))
        Document.FindChildElem("COLOR");
    sscanf(Document.GetChildData().c_str(), "%d %d %d %d", &First, &Second, &Third, &Fourth);
    Keyframe.TextColor = MgmColor(Fourth, Third, Second, First);
    Document.FindChildElem("SHADOWCOLOR");
    sscanf(Document.GetChildData().c_str(), "%d %d %d %d", &First, &Second, &Third, &Fourth);
    Keyframe.ShadowColor = MgmColor(Fourth, Third, Second, First);
    if (Document.FindChildElem("HEIGHT"))
        Keyframe.SetHeight((FLOAT)atof(Document.GetChildData().c_str()));
    if (Document.FindChildElem("SHADOWOFFSETX"))
        Keyframe.ShadowOffsetX = atoi(Document.GetChildData().c_str());
    if (Document.FindChildElem("SHADOWOFFSETY"))
        Keyframe.ShadowOffsetY = atoi(Document.GetChildData().c_str());
    if (Document.FindChildElem("OFFSETY")) {
        FLOAT OffsetY;
        sscanf(Document.GetChildData().c_str(), "%f", &OffsetY);
        Keyframe.OffsetY = OffsetY;
    }
    if (Document.FindChildElem("LEADING"))
        Keyframe.Leading = atoi(Document.GetChildData().c_str());
    if (Document.FindChildElem("TRACKING"))
        Keyframe.Tracking = atoi(Document.GetChildData().c_str());
    VisitRectKeyframe(Keyframe);
}

// MgmFileReader::VisitMaterial
void MgmFileReader::VisitMaterial(MgmMaterial &Material)
{
    if (Document.FindChildElem("ID")) {
        DWORD Value;
        sscanf(Document.GetChildData().c_str(), "%u", &Value);
        Material.Id = Value;
    }
    Document.FindChildElem("NAME");
    Material.SetName(Document.GetChildData().c_str());
    if (Document.FindChildElem("STAGE")) {
        Document.IntoElem();
        if (!Document.FindChildElem("FILE"))
            Document.FindChildElem("TGA");
        Material.LoadFile(Package, Directory.c_str(), Document.GetChildData().c_str());
        if (Document.FindChildElem("REGION")) {
            INT Left, Right, Top, Bottom;
            sscanf(Document.GetChildData().c_str(), "%d %d %d %d", &Left, &Top, &Right, &Bottom);
            Material.SetRegion(MgmImageRegion(Left, Right, Top, Bottom));
        }
        Document.OutOfElem();
    }
}

// MgmFileReader::VisitFrameAction
void MgmFileReader::VisitFrameAction(MgmFrameAction &Action)
{
    Document.FindChildElem("AREALINK");
    Document.IntoElem();
    Action.Link.Accept(*this);
    Document.OutOfElem();
    Document.FindChildElem("FRAMEIDX");
    Action.Frame = atoi(Document.GetChildData().c_str());
}

// MgmFileReader::VisitPushPageAction
void MgmFileReader::VisitPushPageAction(MgmPushPageAction &Action)
{
    if (Document.FindChildElem("PAGELINK")) {
        Document.IntoElem();
        Action.Link.Accept(*this);
        if (Document.FindChildElem("TOPLEVEL"))
            Action.SetTopLevel(atoi(Document.GetChildData().c_str()) != 0);
        Document.OutOfElem();
    }
    if (Document.FindChildElem("TOPLEVEL"))
        Action.SetTopLevel(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("PRIORITY"))
        Action.Priority = atoi(Document.GetChildData().c_str());
}

// MgmFileReader::VisitPopPageAction
void MgmFileReader::VisitPopPageAction(MgmPopPageAction &Action)
{
    if (Document.FindChildElem("MAXPRIORITY"))
        Action.MaxPriority = atoi(Document.GetChildData().c_str());
}

// MgmFileReader::VisitSoundAction
void MgmFileReader::VisitSoundAction(MgmSoundAction &Action)
{
    if (Document.FindChildElem("NUMSOUND"))
        Action.Sound = atoi(Document.GetChildData().c_str());
}

// MgmFileReader::VisitActionHandler
void MgmFileReader::VisitActionHandler(MgmActionHandler &Handler)
{
    while (Document.FindChildElem()) {
        INT Event = FindMgmNameIndex(MGMNAMES_Event, Document.GetChildTagName().c_str());
        Document.IntoElem();
        if (Document.FindChildElem("ACTIONS")) {
            Document.IntoElem();
            while (Document.FindChildElem()) {
                INT Kind = FindMgmNameIndex(MGMNAMES_Action, Document.GetChildTagName().c_str());
                MgmAction *Action = GetMgmObjectFactory()->CreateAction(Kind);
                Document.IntoElem();
                Action->Accept(*this);
                Document.OutOfElem();
                Handler.AddAction(Action, Event);
            }
            Document.OutOfElem();
        }
        Document.OutOfElem();
    }
}

// MgmFileReader::VisitExternalFont
void MgmFileReader::VisitExternalFont(MgmExternalFont &Font)
{
    INT Value;
    Document.FindChildElem("SIZE");
    sscanf(Document.GetChildData().c_str(), "%d", &Value);
    Font.SetSize(Value, MgmGlyphMargins());
    Document.FindChildElem("OFFSETY");
    sscanf(Document.GetChildData().c_str(), "%d", &Value);
    Font.OffsetY = Value;
}

// MgmFileReader::VisitTimedKey
void MgmFileReader::VisitTimedKey(MgmTimedKey &Key)
{
    Document.FindChildElem("IDX");
    Key.Frame = atoi(Document.GetChildData().c_str());
    Document.FindChildElem("INTERPOLATION");
    Key.Interpolation = (EMgmInterpolationMode)FindMgmNameIndex(MGMNAMES_Interpolation,
        Document.GetChildData().c_str());
    Key.Value->Accept(*this);
    if (Document.FindChildElem("ACTIONS")) {
        Document.IntoElem();
        while (Document.FindChildElem()) {
            INT Kind = FindMgmNameIndex(MGMNAMES_Action, Document.GetChildTagName().c_str());
            MgmAction *Action = GetMgmObjectFactory()->CreateAction(Kind);
            Document.IntoElem();
            Action->Accept(*this);
            Document.OutOfElem();
            Key.Actions.push_back(Action);
        }
        Document.OutOfElem();
    }
}

// MgmFileReader::VisitArea
void MgmFileReader::VisitArea(MgmArea &InArea)
{
    Area = &InArea;
    if (Document.FindChildElem("ID")) {
        DWORD Value;
        sscanf(Document.GetChildData().c_str(), "%u", &Value);
        InArea.Id = Value;
    }
    if (Document.FindChildElem("NAME"))
        InArea.Name = Document.GetChildData().c_str();
    Document.FindChildElem("FRAMERATE");
    InArea.SetFrameRate(atoi(Document.GetChildData().c_str()));
    Document.FindChildElem("CURRENTFRAME");
    InArea.SetFrame(atoi(Document.GetChildData().c_str()), false);
    Document.FindChildElem("CHILDREN");
    Document.IntoElem();
    while (Document.FindChildElem()) {
        INT Kind = FindMgmNameIndex(MGMNAMES_Element, Document.GetChildTagName().c_str());
        MgmChild *NewChild = GetMgmObjectFactory()->CreateChild(Kind);
        Document.IntoElem();
        NewChild->Accept(*this);
        Document.OutOfElem();
        InArea.AddChild(NewChild);
    }
    InArea.SetTime(0.0f, false);
    Document.OutOfElem();
}

// MgmFileReader::VisitAreaLink
void MgmFileReader::VisitAreaLink(MgmAreaLink &Link)
{
    if (Document.FindChildElem("TIMING")) {
        INT Timing = FindMgmNameIndex(MGMNAMES_Timing, Document.GetChildData().c_str());
        Link.SetTiming(Timing);
    }
    if (Document.FindChildElem("PACKAGE"))
        Link.Names->SetPackageName(Document.GetChildData().c_str());
    if (Document.FindChildElem("AREA") && Version >= 5.0f) {
        DWORD Value;
        sscanf(Document.GetChildData().c_str(), "%u", &Value);
        Link.Names->AreaId = Value;
    }
}

// MgmFileReader::VisitChild
void MgmFileReader::VisitChild(MgmChild &InChild)
{
    Child = &InChild;
    if (Document.FindChildElem("ID")) {
        DWORD Value;
        sscanf(Document.GetChildData().c_str(), "%u", &Value);
        InChild.Id = Value;
    }
    if (Document.FindChildElem("NAME"))
        InChild.Name = Document.GetChildData().c_str();
    if (Document.FindChildElem("HIDDEN"))
        InChild.SetSuspended(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("MASKMODE"))
        InChild.MaskMode = FindMgmNameIndex(MGMNAMES_Mask, Document.GetChildData().c_str());
    Document.FindChildElem("KEYFRAMES");
    Document.IntoElem();
    while (Document.FindChildElem()) {
        MgmTimedKey *Key =
            GetMgmObjectFactory()->CreateTimedKey(InChild.Content->GetType());
        Document.IntoElem();
        Key->Accept(*this);
        Document.OutOfElem();
        InChild.AddKey(Key);
    }
    Document.OutOfElem();
    if (!Document.FindChildElem("KEYFRAMESOPT") || atoi(Document.GetChildData().c_str()) != 0)
        InChild.ReduceKeys();
    InChild.Content->Accept(*this);
}

// MgmFileReader::VisitWidget
void MgmFileReader::VisitWidget(MgmWidget &Widget)
{
    VisitChild(Widget);
    Document.FindChildElem("NEIGHBORS");
    Document.IntoElem();
    for (INT i = 0; i < MGMDIR_Count; i++) {
        Document.FindChildElem(GetMgmName(MGMNAMES_Direction, i));
        Widget.NeighborNames[i] = Document.GetChildData().c_str();
    }
    Document.OutOfElem();
    if (Document.FindChildElem("DEFAULT"))
        Widget.SetDefault(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("EVENTHANDLERS")) {
        Document.IntoElem();
        while (Document.FindChildElem()) {
            INT Kind = FindMgmNameIndex(MGMNAMES_Handler, Document.GetChildTagName().c_str());
            MgmActionHandler *Handler = GetMgmObjectFactory()->CreateHandler(Kind);
            Document.IntoElem();
            Handler->Accept(*this);
            Document.OutOfElem();
            Widget.PushHandler(MgmWidgetHandlerReference(Handler));
        }
        Document.OutOfElem();
    }
}

// MgmFileReader::VisitPackage: fills the package from the document.
void MgmFileReader::VisitPackage(MgmPackage &InPackage)
{
    Package = &InPackage;
    NumErrors = 0;

    Document.FindElem();
    Document.FindChildElem("NAME");
    InPackage.SetName(Document.GetChildData().c_str());

    Document.FindChildElem("VERSION");
    sscanf(Document.GetChildData().c_str(), "%f", &Version);

    if (Document.FindChildElem("PAGESIZE")) {
        short Width;
        short Height;
        sscanf(Document.GetChildData().c_str(), "%hd %hd", &Width, &Height);
        InPackage.SetPageSize(Width, Height);
    }

    Document.FindChildElem("MATERIALS");
    Document.IntoElem();
    while (Document.FindChildElem()) {
        Document.IntoElem();
        MgmMaterial *Material = GetMgmObjectFactory()->CreateMaterial();
        Material->Accept(*this);
        InPackage.Materials.push_back(Material);
        Document.OutOfElem();
    }
    Document.OutOfElem();

    MagmaString FontDirectory = Directory + "\\Fonts\\";
    if (Document.FindChildElem("FONTSUBST")) {
        Document.IntoElem();
        while (Document.FindChildElem()) {
            INT Kind = FindMgmNameIndex(MGMNAMES_Font, Document.GetChildTagName().c_str());
            Document.IntoElem();
            Document.FindChildElem("NAME");
            MgmFontBase *Font = GetMgmFontCache()->Create(Kind);
            if (Font) {
                Font->Load(FontDirectory.c_str(), Document.GetChildData().c_str(), &InPackage);
                Font->Accept(*this);
                Document.FindChildElem("REPLACES");
                InPackage.AddFontSubstitute(Document.GetChildData().c_str(), Font);
            }
            Document.OutOfElem();
        }
        Document.OutOfElem();
    }

    if (Document.FindChildElem("FONTS")) {
        GetMgmFontCache()->SetDirectory(FontDirectory);
        Document.IntoElem();
        if (Version <= 4.0f) {
            while (Document.FindChildElem()) {
                MgmFontReference Font = GetMgmFontCache()->Get(
                    Document.GetChildData().c_str(), 0, &InPackage);
                if (Font.Object)
                    InPackage.AddFont(Font);
            }
        } else {
            while (Document.FindChildElem()) {
                INT Kind = FindMgmNameIndex(MGMNAMES_Font, Document.GetChildTagName().c_str());
                Document.IntoElem();
                Document.FindChildElem("NAME");
                if (!InPackage.FindFontSubstitute(Document.GetChildData().c_str())) {
                    MgmFontReference Font = GetMgmFontCache()->Get(
                        Document.GetChildData().c_str(), Kind, &InPackage);
                    if (Font.Object) {
                        Font->Accept(*this);
                        InPackage.AddFont(Font);
                    }
                }
                Document.OutOfElem();
            }
        }
        Document.OutOfElem();
    }

    Document.FindChildElem("CHILDREN");
    Document.IntoElem();
    while (Document.FindChildElem()) {
        INT Kind = FindMgmNameIndex(MGMNAMES_Area, Document.GetChildTagName().c_str());
        MgmArea *Area = GetMgmObjectFactory()->CreateArea(Kind);
        Document.IntoElem();
        Area->Accept(*this);
        Document.OutOfElem();
        InPackage.AddArea(Area);
    }
    Document.OutOfElem();

    if (Version >= 5.0f) {
        DWORD Id;
        Document.FindChildElem("LASTACTIVEAREA");
        sscanf(Document.GetChildData().c_str(), "%u", &Id);
        LastActiveArea = InPackage.FindArea(Id);
    }

    if (Document.FindChildElem("DEFAULTMATERIAL")) {
        MgmMaterial *Material =
            InPackage.FindMaterial(MgmNameId(Document.GetChildData().c_str()));
        InPackage.SetDefaultMaterial(Material);
    }

    MgmLinkVisitor Visitor(&InPackage, Packages);
    InPackage.Accept(Visitor);
    NumErrors += Visitor.NumErrors;
}

// CMarkup::CMarkup
inline CMarkup::CMarkup()
{
    SetDoc(NULL);
}

// MgmFileReader::MgmFileReader
MgmFileReader::MgmFileReader(MgmPackage *InPackage, const char *InDirectory, MgmPackageList &InPackages)
    : LastActiveArea(0), Package(InPackage), Version(5.0f), Packages(InPackages), NumErrors(0)
{
    Directory = InDirectory;
}
