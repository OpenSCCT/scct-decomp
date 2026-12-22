// versus_mgm_read_objects.cpp -- fills lists, area kinds, actions and resources from a menu file

#include "versus_mgm_heap.h"
#include "versus_mgm_file_reader.h"
#include "versus_mgm_reader_objects.h"
#include <stdio.h>
#include <stdlib.h>

// MgmFileReader::ReadListContent
void MgmFileReader::ReadListContent(MgmListContent &Content)
{
    if (Document.FindChildElem("BUTTONCOUNT"))
        Content.ButtonCount = atoi(Document.GetChildData().c_str());
    if (Document.FindChildElem("HEADERFOOTERPOS")) {
        Content.HeaderFooterPosition =
            FindMgmNameIndex(MGMNAMES_HeaderFooter, Document.GetChildData().c_str());
    }
    Document.FindChildElem("ITEMLINK");
    Document.IntoElem();
    Content.Item.Accept(*this);
    Document.OutOfElem();
    Document.FindChildElem("HEADERLINK");
    Document.IntoElem();
    Content.Header.Accept(*this);
    Document.OutOfElem();
    Document.FindChildElem("FOOTERLINK");
    Document.IntoElem();
    Content.Footer.Accept(*this);
    Document.OutOfElem();
}

// MgmFileReader::ReadTextEntry
void MgmFileReader::ReadTextEntry(MgmTextEntry &Entry)
{
    if (Document.FindChildElem("LIMIT"))
        Entry.Limit = atoi(Document.GetChildData().c_str());
    Document.FindChildElem("FIELDLINK");
    Document.IntoElem();
    Entry.Field.Accept(*this);
    Document.OutOfElem();
    Document.FindChildElem("CURSORLINK");
    Document.IntoElem();
    Entry.Cursor.Accept(*this);
    Document.OutOfElem();
}

// MgmFileReader::ReadPage
void MgmFileReader::ReadPage(MgmPage &Page)
{
    ReadArea(Page);
    LinkNeighbors(&Page);
}

// MgmFileReader::ReadCheckButton
void MgmFileReader::ReadCheckButton(MgmWidget &Button)
{
    ReadWidget(Button);
}

// MgmFileReader::ReadStateArea
void MgmFileReader::ReadStateArea(MgmStateArea &InArea)
{
    ReadArea(InArea);
    if (!Document.FindChildElem("TIMINGS"))
        Document.FindChildElem("STATES");
    Document.IntoElem();
    for (INT i = 0; i < 5; i++) {
        if (Document.FindChildElem(GetMgmName(MGMNAMES_State, i)))
            InArea.StateFrames[i] = atoi(Document.GetChildData().c_str());
    }
    Document.OutOfElem();
}

// MgmFileReader::ReadToggleArea
void MgmFileReader::ReadToggleArea(MgmToggleArea &InArea)
{
    ReadArea(InArea);
    Document.FindChildElem("TIMINGS");
    Document.IntoElem();
    for (INT i = 0; i < 10; i++) {
        if (Document.FindChildElem(GetMgmName(MGMNAMES_ToggleState, i)))
            InArea.StateFrames[i] = atoi(Document.GetChildData().c_str());
    }
    Document.OutOfElem();
}

// MgmFileReader::ReadCursor
void MgmFileReader::ReadCursor(MgmCursor &Cursor)
{
    ReadArea(Cursor);
    Document.FindChildElem("HOTSPOT");
    MgmPoint HotSpot;
    sscanf(Document.GetChildData().c_str(), "%hd %hd", &HotSpot.X, &HotSpot.Y);
    Cursor.SetHotSpot(HotSpot);
}

// MgmFileReader::ReadMaterial
void MgmFileReader::ReadMaterial(MgmNamedMaterial &Material)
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
        Material.SetFile(File, Directory.c_str(), Document.GetChildData().c_str());
        if (Document.FindChildElem("REGION")) {
            INT Left, Right, Top, Bottom;
            sscanf(Document.GetChildData().c_str(), "%d %d %d %d", &Left, &Top, &Right, &Bottom);
            Material.SetRegion(MgmImageRegion(Left, Right, Top, Bottom));
        }
        Document.OutOfElem();
    }
}

// MgmFileReader::ReadFrameAction
void MgmFileReader::ReadFrameAction(MgmFrameAction &Action)
{
    Document.FindChildElem("AREALINK");
    Document.IntoElem();
    Action.Link.Accept(*this);
    Document.OutOfElem();
    Document.FindChildElem("FRAMEIDX");
    Action.Frame = atoi(Document.GetChildData().c_str());
}

// MgmFileReader::ReadPageAction
void MgmFileReader::ReadPageAction(MgmPageAction &Action)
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

// MgmFileReader::ReadClosePagesAction
void MgmFileReader::ReadClosePagesAction(MgmClosePagesAction &Action)
{
    if (Document.FindChildElem("MAXPRIORITY"))
        Action.MaxPriority = atoi(Document.GetChildData().c_str());
}

// MgmFileReader::ReadSoundAction
void MgmFileReader::ReadSoundAction(MgmSoundAction &Action)
{
    if (Document.FindChildElem("NUMSOUND"))
        Action.Sound = atoi(Document.GetChildData().c_str());
}

// MgmFileReader::ReadFont
void MgmFileReader::ReadFont(MgmFontBase &Font)
{
    INT Value;
    Document.FindChildElem("SIZE");
    sscanf(Document.GetChildData().c_str(), "%d", &Value);
    Font.SetSize(Value, MgmGlyphMargins());
    Document.FindChildElem("OFFSETY");
    sscanf(Document.GetChildData().c_str(), "%d", &Value);
    Font.OffsetY = Value;
}
