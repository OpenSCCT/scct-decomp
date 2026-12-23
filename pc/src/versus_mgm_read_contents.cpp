// versus_mgm_read_contents.cpp -- fills what the elements of an area show from a menu file

#include "versus_mgm_heap.h"
#include "versus_mgm_reader.h"
#include <stdio.h>
#include <stdlib.h>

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
