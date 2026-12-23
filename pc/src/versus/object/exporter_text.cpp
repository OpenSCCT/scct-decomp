// exporter_text.cpp -- UObjectExporterT3D writes an object as text
#include "class_core.h"
#include "../game/hud/hud_globals.h"

// Core.Exporter: writes objects in a file format.
class UExporter : public UObject {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
UClass         *SupportedClass;     // +0x28: the class whose objects it writes
    TArray<FString> FormatExtension;    // +0x2c: file types it writes
    INT             TextIndent;         // +0x38
};

// Core.ObjectExporterT3D
class UObjectExporterT3D : public UExporter {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
// Virtual at +0x58, which this header's UObject does not leave room for.
    UBOOL ExportText(UObject *Object, const TCHAR *Type, FOutputDevice &Out, FOutputDevice *Warn);
};

// The last row of spaces made, and its length: see object/class_tree_usage.cpp.

// MakeSpaces: a row of Count spaces. Name invented from its role.
inline const TCHAR *MakeSpaces(INT Count)
{
    if (Count != SpaceCount) {
        for (SpaceCount = 0; SpaceCount < Count; SpaceCount++)
            SpaceRow[SpaceCount] = ' ';
        SpaceRow[Count] = 0;
    }
    return SpaceRow;
}

void ExportProperties(FOutputDevice &Out, UStruct *ObjectClass, BYTE *Object, INT Indent,
    UStruct *DiffClass, BYTE *DiffData);

// UObjectExporterT3D::ExportText
UBOOL UObjectExporterT3D::ExportText(UObject *Object, const TCHAR *Type, FOutputDevice &Out,
    FOutputDevice *Warn)
{
    Out.Logf(L"%sBegin Object Class=%s Name=%s\r\n", MakeSpaces(TextIndent),
        Object->GetClass()->GetName(), Object->GetName());
    ExportProperties(Out, Object->GetClass(), reinterpret_cast<BYTE *>(Object), TextIndent + 3,
        Object->GetClass(), &Object->GetClass()->Defaults(0));
    Out.Logf(L"%sEnd Object\r\n", MakeSpaces(TextIndent));
    return 1;
}

// Scaffolding for the link, not part of the unit: the exporter is reached through its vtable.
typedef UBOOL (UObjectExporterT3D::*ExportTextType)(UObject *, const TCHAR *, FOutputDevice &,
    FOutputDevice *);
void Driver_ExporterText(ExportTextType *Out) { *Out = &UObjectExporterT3D::ExportText; }
