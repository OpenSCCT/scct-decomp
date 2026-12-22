// versus_mgm_link_visitor.cpp -- resolves the references inside a Magma package after loading

#include "versus_mgm_heap.h"

#include <list>
#include <string.h>

class MgmFont;
class MgmMaterial;
class MgmVisitor;

// A 32-bit identifier: the checksum of a name, or the number a file gives.
struct MgmId {
    unsigned int Value;
};

// Anything a visitor can be sent to.
class MgmObject {
public:
    virtual ~MgmObject();
    virtual void Accept(MgmVisitor *Visitor);
};

// A named timeline of children.
class MgmArea : public MgmObject {
public:
    void SetVisible(unsigned char Value, unsigned char IncludeChildren);
};

// A package: the areas, materials and fonts one .mgm file holds.
class MgmPackage {
public:
    MgmArea *FindArea(MgmId Id);

    unsigned char unk_00[0x40];
    MagmaString Name;
};

typedef std::list<MgmPackage *, MagmaAllocator<MgmPackage *> > MgmPackageList;

MgmPackage *FindPackage(MgmPackageList &Packages, const char *Name);
MgmPackage *FindPackageOfFont(MgmPackageList &Packages, MgmPackage *First, MgmFont *Font);
MgmPackage *FindPackageOfMaterial(MgmPackageList &Packages, MgmPackage *First,
    MgmMaterial *Material);

// The package and the area a link names in the file.
class MgmResourceName {
public:
    ~MgmResourceName();
    bool Resolve(MgmPackage **OutPackage, MgmArea **OutArea, MgmPackage *Package,
        MgmPackageList &Packages);

    MgmId Id;
    MagmaString PackageName;
};

// A reference to an area of a package. The name is only kept until it is resolved.
class MgmAreaLink {
public:
    virtual ~MgmAreaLink();

    void SetArea(MgmPackage *InPackage, MgmArea *InArea);
    void DeleteName()
    {
        delete Name;
        Name = 0;
    }

    void *Timing;
    MgmArea *Area;
    MgmPackage *Package;
    MgmResourceName *Name;
};

// What a child of an area shows. The kinds differ in what they refer to.
class MgmContent : public MgmObject {
public:
    void *Keyframe;
};

class MgmTextContent : public MgmContent {
public:
    MgmFont *Font;
};

class MgmImageContent : public MgmContent {
public:
    MgmMaterial *Material;
};

class MgmButtonContent : public MgmContent {
public:
    unsigned char unk_08[0x14 - 8];
    MgmAreaLink NormalLink;
    MgmAreaLink FocusedLink;
    MgmAreaLink PressedLink;
};

class MgmListContent : public MgmContent {
public:
    unsigned char unk_08[8];
    MgmAreaLink ItemLink;
    MgmAreaLink CursorLink;
};

class MgmSliderContent : public MgmContent {
public:
    unsigned char unk_08[0x10];
    MgmAreaLink BackLink;
    MgmAreaLink FrontLink;
    MgmAreaLink LessLink;
    MgmAreaLink MoreLink;
};

class MgmFrameContent : public MgmContent {
public:
    MgmAreaLink Link;
    unsigned char unk_1c[0x34 - 0x1c];
    MgmMaterial *Material;
};

// A child of an area: its content and the keys that animate it.
class MgmChild : public MgmObject {
public:
    int GetNumKeys() const { return Keys.size(); }

    unsigned char unk_04[0x2c - 4];
    MgmContent *Content;
    std::vector<MgmObject *, MagmaAllocator<MgmObject *> > Keys;
};

// A counted object with the actions a list item runs.
class MgmListItem {
public:
    virtual ~MgmListItem();

    unsigned int References;
    unsigned char unk_08[4];
    MgmObject Actions;
};

template <class T>
class MgmReference {
public:
    MgmReference(T *InObject) : Object(InObject)
    {
        if (Object)
            ++Object->References;
    }
    MgmReference(const MgmReference &Other) : Object(Other.Object)
    {
        if (Object)
            ++Object->References;
    }
    ~MgmReference()
    {
        if (Object) {
            if (Object->References <= 1)
                delete Object;
            else
                --Object->References;
        }
    }
    T *operator->() const { return Object; }

private:
    T *Object;
};

typedef MgmReference<MgmListItem> MgmListItemReference;

class MgmListChild : public MgmChild {
public:
    MgmListItemReference GetItem(int Index) const;
    int GetNumItems() const { return Items.size(); }

    unsigned char unk_40[0xd8 - 0x40];
    std::vector<MgmListItemReference, MagmaAllocator<MgmListItemReference> > Items;
};

// A sequence of actions, and the sequences one event of a widget runs.
class MgmActionList : public MgmObject {
public:
    std::vector<MgmObject *, MagmaAllocator<MgmObject *> > Actions;
};

class MgmActionHandler : public MgmObject {
public:
    int GetNumActions(int Event) const;
    MgmObject *GetAction(int Index, int Event) const;
};

// An action that opens an area.
class MgmLinkAction : public MgmObject {
public:
    MgmAreaLink Link;
};

// The visitor's base: its other members do nothing or pass the visitor on.
class MgmVisitor {
public:
    virtual ~MgmVisitor() {}
};

// Its members are in the order of its virtual function table; the kinds of object no function of
// this file handles are not identified.
class MgmDefaultVisitor : public MgmVisitor {
public:
    virtual void VisitPackage(MgmPackage *InPackage);
    virtual void VisitText(MgmTextContent *Content) {}
    virtual void VisitImage(MgmImageContent *Content) {}
    virtual void VisitButton(MgmButtonContent *Content) {}
    virtual void VisitList(MgmListContent *Content) {}
    virtual void VirtualSlot6(MgmObject *Object) {}
    virtual void VisitSlider(MgmSliderContent *Content) {}
    virtual void VisitFrame(MgmFrameContent *Content) {}
    virtual void VisitFrameA(MgmFrameContent *Content) { VisitFrame(Content); }
    virtual void VisitFrameB(MgmFrameContent *Content) { VisitFrameA(Content); }
    virtual void VisitFrameC(MgmFrameContent *Content) { VisitFrameB(Content); }
    virtual void VisitArea(MgmArea *InArea);
    virtual void VirtualSlot13(MgmObject *Object);
    virtual void VirtualSlot14(MgmObject *Object);
    virtual void VirtualSlot15(MgmObject *Object);
    virtual void VirtualSlot16(MgmObject *Object);
    virtual void VisitChild(MgmChild *InChild);
    virtual void VisitActionList(MgmActionList *List);
    virtual void VirtualSlot19(MgmObject *Object) {}
    virtual void VirtualSlot20(MgmObject *Object) {}
    virtual void VirtualSlot21(MgmObject *Object) {}
    virtual void VirtualSlot22(MgmObject *Object) {}
    virtual void VirtualSlot23(MgmObject *Object) {}
    virtual void VisitListChild(MgmListChild *List);
    virtual void VirtualSlot25(MgmObject *Object);
    virtual void VirtualSlot26(MgmObject *Object);
    virtual void VirtualSlot27(MgmObject *Object) {}
    virtual void VirtualSlot28(MgmObject *Object) {}
    virtual void VisitLinkActionA(MgmLinkAction *Action) {}
    virtual void VisitLinkActionB(MgmLinkAction *Action) {}
    virtual void VisitLinkActionC(MgmLinkAction *Action) {}
    virtual void VisitLinkActionD(MgmLinkAction *Action) {}
    virtual void VirtualSlot33(MgmObject *Object) {}
    virtual void VirtualSlot34(MgmObject *Object) {}
    virtual void VisitActionHandler(MgmActionHandler *Handler) {}
};

// Resolves the references between the objects of a package and counts those it cannot resolve.
class MgmLinkVisitor : public MgmDefaultVisitor {
public:
    MgmLinkVisitor(MgmPackage *InPackage, MgmPackageList &InPackages);

    virtual void VisitText(MgmTextContent *Content);
    virtual void VisitImage(MgmImageContent *Content);
    virtual void VisitButton(MgmButtonContent *Content);
    virtual void VisitList(MgmListContent *Content);
    virtual void VisitSlider(MgmSliderContent *Content);
    virtual void VisitFrame(MgmFrameContent *Content);
    virtual void VisitArea(MgmArea *InArea);
    virtual void VisitChild(MgmChild *InChild);
    virtual void VisitActionList(MgmActionList *List);
    virtual void VisitListChild(MgmListChild *List);
    virtual void VisitLinkActionA(MgmLinkAction *Action);
    virtual void VisitActionHandler(MgmActionHandler *Handler);

private:
    void ResolveLink(MgmAreaLink *Link);

    int NumErrors;
    MgmPackage *Package;
    MgmPackageList &Packages;
    MgmChild *Child;
    MgmArea *Area;
};

// MgmLinkVisitor::VisitImage
void MgmLinkVisitor::VisitImage(MgmImageContent *Content)
{
    if (Content->Material && !FindPackageOfMaterial(Packages, Package, Content->Material)) {
        Content->Material = 0;
        ++NumErrors;
    }
}

// MgmLinkVisitor::VisitArea
void MgmLinkVisitor::VisitArea(MgmArea *InArea)
{
    Area = InArea;
    MgmDefaultVisitor::VisitArea(InArea);
}

// MgmLinkVisitor::VisitText
void MgmLinkVisitor::VisitText(MgmTextContent *Content)
{
    if (Content->Font && !FindPackageOfFont(Packages, Package, Content->Font)) {
        Content->Font = 0;
        ++NumErrors;
    }
}

// MgmLinkVisitor::VisitActionHandler
void MgmLinkVisitor::VisitActionHandler(MgmActionHandler *Handler)
{
    for (int Event = 0; Event < 12; ++Event) {
        for (int i = 0; i < Handler->GetNumActions(Event); ++i)
            Handler->GetAction(i, Event)->Accept(this);
    }
}

// MgmLinkVisitor::ResolveLink: turns the names of a link into a package and an area.
void MgmLinkVisitor::ResolveLink(MgmAreaLink *Link)
{
    MgmPackage *LinkPackage;
    MgmArea *LinkArea;
    MgmResourceName *Name = Link->Name;
    if (!Name->Resolve(&LinkPackage, &LinkArea, Package, Packages))
        ++NumErrors;
    Link->SetArea(LinkPackage, LinkArea);
}

// MgmLinkVisitor::MgmLinkVisitor
MgmLinkVisitor::MgmLinkVisitor(MgmPackage *InPackage, MgmPackageList &InPackages)
    : NumErrors(0), Package(InPackage), Packages(InPackages)
{
}

// MgmListChild::GetItem
MgmListItemReference MgmListChild::GetItem(int Index) const
{
    return Items[Index];
}

// MgmLinkVisitor::VisitChild
void MgmLinkVisitor::VisitChild(MgmChild *InChild)
{
    Child = InChild;
    InChild->Content->Accept(this);
    for (int i = 0; i < InChild->GetNumKeys(); ++i)
        InChild->Keys[i]->Accept(this);
}

// MgmLinkVisitor::VisitListChild
void MgmLinkVisitor::VisitListChild(MgmListChild *List)
{
    for (int i = 0; i < List->GetNumItems(); ++i)
        List->GetItem(i)->Actions.Accept(this);
    VisitChild(List);
}

// MgmLinkVisitor::VisitActionList
void MgmLinkVisitor::VisitActionList(MgmActionList *List)
{
    for (unsigned int i = 0; i < List->Actions.size(); ++i)
        List->Actions[i]->Accept(this);
}

// MgmLinkVisitor::VisitFrame
void MgmLinkVisitor::VisitFrame(MgmFrameContent *Content)
{
    ResolveLink(&Content->Link);
    Content->Link.DeleteName();
    if (Content->Material && !FindPackageOfMaterial(Packages, Package, Content->Material)) {
        Content->Material = 0;
        ++NumErrors;
    }
}

// MgmLinkVisitor::VisitButton
void MgmLinkVisitor::VisitButton(MgmButtonContent *Content)
{
    ResolveLink(&Content->NormalLink);
    ResolveLink(&Content->FocusedLink);
    ResolveLink(&Content->PressedLink);
    Content->NormalLink.DeleteName();
    Content->FocusedLink.DeleteName();
    Content->PressedLink.DeleteName();
}

// MgmLinkVisitor::VisitList: the cursor's area starts hidden.
void MgmLinkVisitor::VisitList(MgmListContent *Content)
{
    ResolveLink(&Content->ItemLink);
    ResolveLink(&Content->CursorLink);
    Content->ItemLink.DeleteName();
    Content->CursorLink.DeleteName();
    if (Content->CursorLink.Area)
        Content->CursorLink.Area->SetVisible(0, 0);
}

// MgmLinkVisitor::VisitSlider
void MgmLinkVisitor::VisitSlider(MgmSliderContent *Content)
{
    ResolveLink(&Content->BackLink);
    ResolveLink(&Content->FrontLink);
    ResolveLink(&Content->LessLink);
    ResolveLink(&Content->MoreLink);
    Content->BackLink.DeleteName();
    Content->FrontLink.DeleteName();
    Content->LessLink.DeleteName();
    Content->MoreLink.DeleteName();
}

// MgmLinkVisitor::VisitLinkActionA: the other three link actions share this code.
void MgmLinkVisitor::VisitLinkActionA(MgmLinkAction *Action)
{
    ResolveLink(&Action->Link);
    Action->Link.DeleteName();
}
