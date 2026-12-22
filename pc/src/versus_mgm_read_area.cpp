// versus_mgm_read_area.cpp -- fills areas, their elements, keys and handlers from a menu file

#include "versus_mgm_heap.h"
#include "versus_mgm_file_reader.h"
#include <stdio.h>
#include <stdlib.h>

// MgmFileReader::ReadLinkAction
void MgmFileReader::ReadLinkAction(MgmLinkAction &Action)
{
    if (Document.FindChildElem("AREALINK")) {
        Document.IntoElem();
        Action.Link.Accept(*this);
        Document.OutOfElem();
    }
}

// MgmFileReader::ReadActionTable
void MgmFileReader::ReadActionTable(MgmActionTable &Table)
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
                Table.AddAction(Action, Event);
            }
            Document.OutOfElem();
        }
        Document.OutOfElem();
    }
}

// MgmFileReader::ReadTimedKey
void MgmFileReader::ReadTimedKey(MgmTimedKey &Key)
{
    Document.FindChildElem("IDX");
    Key.Frame = atoi(Document.GetChildData().c_str());
    Document.FindChildElem("INTERPOLATION");
    Key.Interpolation =
        FindMgmNameIndex(MGMNAMES_Interpolation, Document.GetChildData().c_str());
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

// MgmFileReader::ReadArea
void MgmFileReader::ReadArea(MgmArea &InArea)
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
    InArea.SetFrame(atoi(Document.GetChildData().c_str()));
    Document.FindChildElem("CHILDREN");
    Document.IntoElem();
    while (Document.FindChildElem()) {
        INT Kind = FindMgmNameIndex(MGMNAMES_Element, Document.GetChildTagName().c_str());
        MgmElement *Child = GetMgmObjectFactory()->CreateElement(Kind);
        Document.IntoElem();
        Child->Accept(*this);
        Document.OutOfElem();
        InArea.AddElement(Child);
    }
    InArea.SetTime(0.0f, 0);
    Document.OutOfElem();
}

// MgmFileReader::ReadAreaLink
void MgmFileReader::ReadAreaLink(MgmAreaLink &Link)
{
    if (Document.FindChildElem("TIMING")) {
        INT Timing = FindMgmNameIndex(MGMNAMES_Timing, Document.GetChildData().c_str());
        Link.SetTiming(Timing);
    }
    if (Document.FindChildElem("PACKAGE"))
        Link.Names->SetFileName(Document.GetChildData().c_str());
    if (Document.FindChildElem("AREA") && Version >= 5.0f) {
        DWORD Value;
        sscanf(Document.GetChildData().c_str(), "%u", &Value);
        Link.Names->AreaId = Value;
    }
}

// MgmFileReader::ReadElement
void MgmFileReader::ReadElement(MgmElement &InElement)
{
    Element = &InElement;
    if (Document.FindChildElem("ID")) {
        DWORD Value;
        sscanf(Document.GetChildData().c_str(), "%u", &Value);
        InElement.Id = Value;
    }
    if (Document.FindChildElem("NAME"))
        InElement.Name = Document.GetChildData().c_str();
    if (Document.FindChildElem("HIDDEN"))
        InElement.SetHidden(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("MASKMODE"))
        InElement.MaskMode = FindMgmNameIndex(MGMNAMES_Mask, Document.GetChildData().c_str());
    Document.FindChildElem("KEYFRAMES");
    Document.IntoElem();
    while (Document.FindChildElem()) {
        MgmTimedKey *Key =
            GetMgmObjectFactory()->CreateTimedKey(InElement.Content->GetType());
        Document.IntoElem();
        Key->Accept(*this);
        Document.OutOfElem();
        InElement.AddKey(Key);
    }
    Document.OutOfElem();
    if (!Document.FindChildElem("KEYFRAMESOPT") || atoi(Document.GetChildData().c_str()) != 0)
        InElement.ReduceKeys();
    InElement.Content->Accept(*this);
}

// MgmFileReader::ReadWidget
void MgmFileReader::ReadWidget(MgmWidget &Widget)
{
    ReadElement(Widget);
    Document.FindChildElem("NEIGHBORS");
    Document.IntoElem();
    for (INT i = 0; i < 4; i++) {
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
            Handler->Actions.Accept(*this);
            Document.OutOfElem();
            Widget.PushHandler(MgmHandlerReference(Handler));
        }
        Document.OutOfElem();
    }
}
