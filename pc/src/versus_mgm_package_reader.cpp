// versus_mgm_package_reader.cpp -- reads a Magma package from its .mgm file

#include "versus_mgm_heap.h"
#include "versus_markup.h"
#include "versus_mgm_link_visitor.h"
#include "versus_mgm_reader.h"

#include <stdio.h>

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
