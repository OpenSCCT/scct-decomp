// versus_mgm_read_contents.cpp -- fills what the elements of an area show from a menu file

#include "versus_mgm_heap.h"
#include "versus_mgm_file_reader.h"
#include <stdio.h>
#include <stdlib.h>

// MgmFileReader::ReadTextContent
void MgmFileReader::ReadTextContent(MgmTextContent &Content)
{
    if (Document.FindChildElem("FONTLINK")) {
        Document.IntoElem();
        Document.FindChildElem("NAME");
        MagmaString FontName = Document.GetChildData();
        Document.FindChildElem("PACKAGE");
        MagmaString FileName = Document.GetChildData();
        MgmFile *FontFile;
        if (_stricmp(FileName.c_str(), File->Name.c_str()) == 0)
            FontFile = File;
        else
            FontFile = FindMgmFile(Files, FileName.c_str());
        MgmFont *Font = 0;
        if (FontFile)
            Font = FontFile->FindFont(FontName.c_str());
        if (!Font)
            NumErrors++;
        Content.Font = Font;
        Document.OutOfElem();
    } else if (Document.FindChildElem("FONT")) {
        MgmFont *Font = File->FindFont(Document.GetChildData().c_str());
        Content.Font = Font;
    }
    if (Document.FindChildElem("ALIGNMENT"))
        Content.Alignment = FindMgmNameIndex(MGMNAMES_Alignment, Document.GetChildData().c_str());
    if (Document.FindChildElem("BOLD"))
        Content.SetBold(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("ITALICS"))
        Content.SetItalics(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("UNDERLINED"))
        Content.SetUnderlined(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("WRAPPING") || Document.FindChildElem("WRAP"))
        Content.SetWrapping(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("CLIPPING"))
        Content.SetClipping(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("ELLIPSIS"))
        Content.SetEllipsis(atoi(Document.GetChildData().c_str()) != 0);
    if (Document.FindChildElem("AUTOSIZED"))
        Content.SetAutoSized(atoi(Document.GetChildData().c_str()) != 0);
    Content.SetText(GetMgmObjectFactory()->CreateText(MgmWiden(Area->Name.c_str()).c_str(),
        MgmWiden(Element->Name.c_str()).c_str()));
    Content.bNamedText = true;
}

// MgmFileReader::ReadImageContent
void MgmFileReader::ReadImageContent(MgmImageContent &Content)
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
        MagmaString FileName = Document.GetChildData();
        MgmFile *MaterialFile;
        if (_stricmp(FileName.c_str(), File->Name.c_str()) == 0)
            MaterialFile = File;
        else
            MaterialFile = FindMgmFile(Files, FileName.c_str());
        MgmMaterial *Material = 0;
        if (MaterialFile)
            Material = MaterialFile->FindMaterial(Id);
        if (!Material)
            NumErrors++;
        Content.Material = Material;
        Document.OutOfElem();
    } else if (Document.FindChildElem("MATERIAL")) {
        MgmMaterial *Material = File->FindNamedMaterial(Document.GetChildData().c_str());
        Content.Material = Material;
    }
    if (Document.FindChildElem("BLENDINGMODE"))
        Content.Blending = FindMgmNameIndex(MGMNAMES_Blending, Document.GetChildData().c_str());
}

// MgmFileReader::ReadSlider
void MgmFileReader::ReadSlider(MgmSlider &Slider)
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

// MgmFileReader::ReadAreaContent
void MgmFileReader::ReadAreaContent(MgmAreaContent &Content)
{
    if (Document.FindChildElem("LABEL")) {
        Content.SetDefaultText(GetMgmObjectFactory()->CreateText(
            MgmWiden(Area->Name.c_str()).c_str(), MgmWiden(Element->Name.c_str()).c_str()));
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
        MagmaString FileName = Document.GetChildData();
        MgmFile *MaterialFile;
        if (_stricmp(FileName.c_str(), File->Name.c_str()) == 0)
            MaterialFile = File;
        else
            MaterialFile = FindMgmFile(Files, FileName.c_str());
        MgmMaterial *Material = 0;
        if (MaterialFile)
            Material = MaterialFile->FindMaterial(Id);
        if (!Material)
            NumErrors++;
        Content.DefaultMaterial = Material;
        Document.OutOfElem();
    } else if (Document.FindChildElem("MATERIAL")) {
        MgmMaterial *Material = File->FindNamedMaterial(Document.GetChildData().c_str());
        Content.DefaultMaterial = Material;
    }
    if (Document.FindChildElem("TIMING")) {
        INT Timing = FindMgmNameIndex(MGMNAMES_Timing, Document.GetChildData().c_str());
        Content.Link.SetTiming(Timing);
    } else if (Document.FindChildElem("SYNCHRONIZED")) {
        Content.Link.SetTiming(atoi(Document.GetChildData().c_str()) != 0 ? 2 : 0);
    }
    Document.FindChildElem("LINK");
    Document.IntoElem();
    Content.Link.Accept(*this);
    Document.OutOfElem();
}
