// versus_mgm_package_reader.cpp -- reads a Magma package from its .mgm file

#include "versus_mgm_heap.h"
#include "versus_markup.h"

#include <stdio.h>

class MgmPackage;
class MgmPackageReader;

// A 32-bit identifier: the checksum of a name, or the number a file gives.
class MgmId {
public:
    MgmId(unsigned int InValue) : Value(InValue) {}
    unsigned int Value;
};

MgmId MgmNameId(const char *Name);

// The number of a name in one of the library's name tables.
int FindMgmNameIndex(int Table, const char *Name);

// An object of the package that reads itself from the file.
class MgmObject {
public:
    virtual ~MgmObject();
    virtual void Read(MgmPackageReader *Reader);
};

class MgmArea : public MgmObject {
};

class MgmMaterial : public MgmObject {
};

// A counted resource, here always a font.
class MgmResource {
public:
    virtual ~MgmResource();
    virtual bool Load(const char *Directory, const char *Name, MgmPackage *Package);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void Read(MgmPackageReader *Reader);

    unsigned int References;
};

template <class T>
class MgmReference {
public:
    MgmReference(const MgmReference &Other) : Object(Other.Object) { Acquire(); }
    ~MgmReference() { Release(); }
    T *operator->() const { return Object; }

    T *Object;

private:
    void Acquire()
    {
        if (Object)
            ++Object->References;
    }
    void Release()
    {
        if (Object) {
            if (Object->References <= 1)
                delete Object;
            else
                --Object->References;
        }
    }
};

typedef MgmReference<MgmResource> MgmResourceReference;

// The cache of loaded resources.
class MgmResourceCache {
public:
    MgmResource *Create(int Kind);
    void SetDirectory(const MagmaString &InDirectory);
    MgmResourceReference Get(const char *Name, int Kind, MgmPackage *Package);
};

MgmResourceCache *GetMgmResourceCache();

// Makes objects of the kinds a file names.
class MgmObjectFactory {
public:
    MgmArea *CreateArea(int Kind);
    MgmMaterial *CreateMaterial();
};

MgmObjectFactory *GetMgmObjectFactory();

// Visits every object of a package.
class MgmVisitor {
public:
    virtual ~MgmVisitor() {}
};

// Resolves the references between the objects of a package and counts the ones it cannot.
class MgmLinkVisitor : public MgmVisitor {
public:
    MgmLinkVisitor(MgmPackage *InPackage, void *InHost);

    int NumErrors;
    MgmPackage *Package;
    void *Host;
    unsigned char unk_10[8];
};

typedef std::vector<MgmResourceReference, MagmaAllocator<MgmResourceReference> > MgmResourceList;

// A package: the pages, materials and fonts one .mgm file holds.
class MgmPackage {
public:
    virtual ~MgmPackage();
    virtual void Accept(MgmVisitor *Visitor);

    void SetName(const MagmaString &InName) { Name = InName; }
    void SetPageSize(short InWidth, short InHeight)
    {
        PageWidth = InWidth;
        PageHeight = InHeight;
    }
    void AddResource(const MgmResourceReference &Resource) { Resources.push_back(Resource); }
    void AddArea(MgmArea *Area);
    void AddFontSubstitute(const char *Replaced, MgmResource *Font);
    MgmResource *FindFontSubstitute(const char *Replaced);
    MgmArea *FindArea(MgmId Id);
    MgmMaterial *FindMaterial(MgmId Id);
    void SetDefaultMaterial(MgmMaterial *Material);

    std::vector<MgmArea *, MagmaAllocator<MgmArea *> > Areas;
    std::vector<MgmMaterial *, MagmaAllocator<MgmMaterial *> > Materials;
    MgmResourceList Resources;
    unsigned char unk_34[0xc];
    MagmaString Name;
    MgmMaterial *DefaultMaterial;
    short PageWidth;
    short PageHeight;
};

// Reads a package from some stored form.
class MgmReader {
public:
    virtual ~MgmReader() {}
    virtual void Read(MgmPackage *InPackage) = 0;
};

// Reads a package from its document.
class MgmPackageReader : public MgmReader {
public:
    MgmPackageReader(MgmPackage *InPackage, const char *InDirectory, void *InHost);
    virtual ~MgmPackageReader() {}
    virtual void Read(MgmPackage *InPackage);

private:
    CMarkup Document;
    MgmArea *LastActiveArea;
    MgmPackage *Package;
    float Version;
    MagmaString Directory;
    void *Host;
    int NumErrors;
};

// MgmPackageReader::Read: fills the package from the document.
void MgmPackageReader::Read(MgmPackage *InPackage)
{
    Package = InPackage;
    NumErrors = 0;

    Document.FindElem();
    Document.FindChildElem("NAME");
    InPackage->SetName(Document.GetChildData().c_str());

    Document.FindChildElem("VERSION");
    sscanf(Document.GetChildData().c_str(), "%f", &Version);

    if (Document.FindChildElem("PAGESIZE")) {
        short Width;
        short Height;
        sscanf(Document.GetChildData().c_str(), "%hd %hd", &Width, &Height);
        InPackage->SetPageSize(Width, Height);
    }

    Document.FindChildElem("MATERIALS");
    Document.IntoElem();
    while (Document.FindChildElem()) {
        Document.IntoElem();
        MgmMaterial *Material = GetMgmObjectFactory()->CreateMaterial();
        Material->Read(this);
        InPackage->Materials.push_back(Material);
        Document.OutOfElem();
    }
    Document.OutOfElem();

    MagmaString FontDirectory = Directory + "\\Fonts\\";
    if (Document.FindChildElem("FONTSUBST")) {
        Document.IntoElem();
        while (Document.FindChildElem()) {
            int Kind = FindMgmNameIndex(8, Document.GetChildTagName().c_str());
            Document.IntoElem();
            Document.FindChildElem("NAME");
            MgmResource *Font = GetMgmResourceCache()->Create(Kind);
            if (Font) {
                Font->Load(FontDirectory.c_str(), Document.GetChildData().c_str(), InPackage);
                Font->Read(this);
                Document.FindChildElem("REPLACES");
                InPackage->AddFontSubstitute(Document.GetChildData().c_str(), Font);
            }
            Document.OutOfElem();
        }
        Document.OutOfElem();
    }

    if (Document.FindChildElem("FONTS")) {
        GetMgmResourceCache()->SetDirectory(FontDirectory);
        Document.IntoElem();
        if (Version <= 4.0f) {
            while (Document.FindChildElem()) {
                MgmResourceReference Font = GetMgmResourceCache()->Get(
                    Document.GetChildData().c_str(), 0, InPackage);
                if (Font.Object)
                    InPackage->AddResource(Font);
            }
        } else {
            while (Document.FindChildElem()) {
                int Kind = FindMgmNameIndex(8, Document.GetChildTagName().c_str());
                Document.IntoElem();
                Document.FindChildElem("NAME");
                if (!InPackage->FindFontSubstitute(Document.GetChildData().c_str())) {
                    MgmResourceReference Font = GetMgmResourceCache()->Get(
                        Document.GetChildData().c_str(), Kind, InPackage);
                    if (Font.Object) {
                        Font->Read(this);
                        InPackage->AddResource(Font);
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
        int Kind = FindMgmNameIndex(0, Document.GetChildTagName().c_str());
        MgmArea *Area = GetMgmObjectFactory()->CreateArea(Kind);
        Document.IntoElem();
        Area->Read(this);
        Document.OutOfElem();
        InPackage->AddArea(Area);
    }
    Document.OutOfElem();

    if (Version >= 5.0f) {
        unsigned int Id;
        Document.FindChildElem("LASTACTIVEAREA");
        sscanf(Document.GetChildData().c_str(), "%u", &Id);
        LastActiveArea = InPackage->FindArea(Id);
    }

    if (Document.FindChildElem("DEFAULTMATERIAL")) {
        MgmMaterial *Material =
            InPackage->FindMaterial(MgmNameId(Document.GetChildData().c_str()));
        InPackage->SetDefaultMaterial(Material);
    }

    MgmLinkVisitor Visitor(InPackage, Host);
    InPackage->Accept(&Visitor);
    NumErrors += Visitor.NumErrors;
}

// CMarkup::CMarkup
inline CMarkup::CMarkup()
{
    SetDoc(NULL);
}

// MgmPackageReader::MgmPackageReader
MgmPackageReader::MgmPackageReader(MgmPackage *InPackage, const char *InDirectory, void *InHost)
    : LastActiveArea(0), Package(InPackage), Version(5.0f), Host(InHost), NumErrors(0)
{
    Directory = InDirectory;
}
