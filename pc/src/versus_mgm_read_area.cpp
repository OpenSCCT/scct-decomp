// versus_mgm_read_area.cpp -- fills areas, their elements, keys and handlers from a menu file

#include "versus_mgm_heap.h"
#include "versus_mgm_inlines.h"
#include "versus_mgm_reader.h"
#include <stdio.h>
#include <stdlib.h>

// MgmFileReader::VisitContinueAction
void MgmFileReader::VisitContinueAction(MgmContinueAction &Action)
{
    if (Document.FindChildElem("AREALINK")) {
        Document.IntoElem();
        Action.Link.Accept(*this);
        Document.OutOfElem();
    }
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
