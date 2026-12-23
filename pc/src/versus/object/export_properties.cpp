// export_properties.cpp -- writing an object's properties as text
#include "class_core.h"
#include "../game/hud/hud_globals.h"
#include "object_flags.h"

enum {
    CPF_ExportObject = 0x8
};
enum {
    PPF_Delimited = 0x2
};

// The exporters' entry point. Its name is the recorded one at 0x4f470.
class UExporter : public UObject {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
static void ExportToOutputDevice(UObject *Object, UExporter *InExporter, FOutputDevice &Out,
        const TCHAR *FileType, INT Indent);
};

// FAKEMATCH: UProperty::Port, the virtual function after those that object/class_core.h declares.
class UPortedProperty : public UProperty {
public:
    virtual UBOOL Port();
};

// A property iterator that tells which structure it has reached.
class FStructPropertyIterator : public TFieldIterator<UProperty, CLASS_IsAUProperty> {
public:
    FStructPropertyIterator(UStruct *InStruct) : TFieldIterator<UProperty, CLASS_IsAUProperty>(InStruct) {}
    UStruct *GetStruct() const { return Struct; }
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

// IsChildOf: whether the structure is Base or inherits from it.
inline UBOOL IsChildOf(const UStruct *Struct, const UStruct *Base)
{
    for (; Struct; Struct = static_cast<const UStruct *>(Struct->SuperField))
        if (Struct == Base)
            return 1;
    return 0;
}

// Retail keeps these texts in writable data, apart from the pooled literals.
TCHAR ElementFileType[] = L"T3D";
TCHAR ElementFormat[] = L"%s %s(%i)=%s\r\n";
TCHAR ObjectFileType[] = L"T3D";
TCHAR ValueFormat[] = L"%s %s=%s\r\n";
TCHAR IndexedValueFormat[] = L"%s %s(%i)=%s\r\n";

// ExportProperties: writes each property that differs from DiffData as a line of text, with the
// objects it owns before it. Name invented from its role.
void ExportProperties(FOutputDevice &Out, UStruct *ObjectClass, BYTE *Object, INT Indent,
    UStruct *DiffClass, BYTE *DiffData)
{
    for (FStructPropertyIterator It(ObjectClass); It; ++It) {
        if (!static_cast<UPortedProperty *>(*It)->Port())
            continue;
        for (INT i = 0; i < It->ArrayDim; i++) {
            TCHAR Value[4096];
            if (It->IsA(UArrayProperty::StaticClass())) {
                UProperty *Inner = Cast<UArrayProperty>(*It)->Inner;
                UBOOL bExportObjects = (It->PropertyFlags & CPF_ExportObject)
                    && Inner->IsA(UObjectProperty::StaticClass());
                FArray *Array = reinterpret_cast<FArray *>(
                    Object + It->Offset + i * It->ElementSize);
                for (INT j = 0; j < Array->Num(); j++) {
                    BYTE *Data = static_cast<BYTE *>(Array->Data);
                    if (Inner->ExportText(j, Value, Data, 0, PPF_Delimited)) {
                        if (bExportObjects) {
                            UObject *Owned = static_cast<UObject **>(Array->Data)[j];
                            if (Owned && !(Owned->ObjectFlags & RF_TagImp)) {
                                UExporter::ExportToOutputDevice(Owned, 0, Out, ElementFileType,
                                    Indent + 1);
                                Owned->ObjectFlags |= RF_TagImp;
                            }
                        }
                        Out.Logf(ElementFormat, MakeSpaces(Indent), It->GetName(), j, Value);
                    }
                }
            } else if (It->ExportText(i, Value, Object,
                    DiffClass && IsChildOf(DiffClass, It.GetStruct()) ? DiffData : 0,
                    PPF_Delimited)) {
                if (It->IsA(UObjectProperty::StaticClass())
                    && (It->PropertyFlags & CPF_ExportObject)) {
                    UObject *Owned = *reinterpret_cast<UObject **>(
                        Object + It->Offset + i * It->ElementSize);
                    if (Owned && !(Owned->ObjectFlags & RF_TagImp)) {
                        UExporter::ExportToOutputDevice(Owned, 0, Out, ObjectFileType,
                            Indent + 1);
                        Owned->ObjectFlags |= RF_TagImp;
                    }
                }
                if (It->ArrayDim == 1)
                    Out.Logf(ValueFormat, MakeSpaces(Indent), It->GetName(), Value);
                else
                    Out.Logf(IndexedValueFormat, MakeSpaces(Indent), It->GetName(), i, Value);
            }
        }
    }
}
