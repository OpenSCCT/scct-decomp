// versus_mgm_read_objects.cpp -- fills lists, area kinds, actions and resources from a menu file

#include "versus_mgm_heap.h"
#include "versus_mgm_reader.h"
#include <stdio.h>
#include <stdlib.h>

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
