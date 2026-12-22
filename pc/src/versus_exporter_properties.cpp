// versus_exporter_properties.cpp -- UExporter registers its script properties
#include "versus_build.h"
#include "versus_native_properties.h"

// Core.Exporter: writes objects in a file format.
class UExporter : public UObject {
public:
    UClass         *SupportedClass;     // +0x28: the class whose objects it writes
    TArray<FString> FormatExtension;    // +0x2c: file types it writes

    void StaticConstructor();
};

#define STRUCT_OFFSET(Type, Member) ((INT)&((Type *)0)->Member)
static const DWORD RF_Public = 4;
static const EName NAME_Formats = (EName)44;
static const EName NAME_StrProperty0 = (EName)45;

// UExporter::StaticConstructor
void UExporter::StaticConstructor()
{
    UArrayProperty *FormatsProperty = new (GetClass(), NAME_Formats, RF_Public)
        UArrayProperty(EC_CppProperty, STRUCT_OFFSET(UExporter, FormatExtension), NAME_None, 0);
    FormatsProperty->Inner = new (FormatsProperty, NAME_StrProperty0, RF_Public) UStrProperty;
}

// Scaffolding for the link, not part of the unit: UExporter's class registration takes the
// callback's address.
typedef void (UExporter::*StaticConstructorCallback)();
void Driver_ExporterProperties(StaticConstructorCallback *Out)
{
    *Out = &UExporter::StaticConstructor;
}
