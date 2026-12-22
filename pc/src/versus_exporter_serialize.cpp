// versus_exporter_serialize.cpp -- UExporter archives its members; UObjectExporterT3D describes
// what it writes
#include "versus_core_objects.h"

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *Data, INT Num);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    // The compiler puts the overload that is declared last first in the vtable.
    virtual FArchive &operator<<(FName &Name);          // +0x1c
    virtual FArchive &operator<<(UObject *&Object);     // +0x18
};

FArchive &operator<<(FArchive &Ar, TArray<FString> &Strings);

// Core.Exporter: writes objects in a file format.
class UExporter : public UObject {
public:
    virtual void Serialize(FArchive &Ar);

    UClass         *SupportedClass;     // +0x28: the class whose objects it writes
    TArray<FString> FormatExtension;    // +0x2c: file types it writes
    INT             TextIndent;         // +0x38
    DWORD           bText : 1;          // +0x3c: name inferred, the bit marks a text format
};

// Core.ObjectExporterT3D
class UObjectExporterT3D : public UExporter {
public:
    void StaticConstructor();
};

// Room for one more element.
inline void *operator new(unsigned int, TArray<FString> &Array)
{
    INT Index = Array.Add();
    return &Array(Index);
}

// UExporter::Serialize
void UExporter::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << *(UObject **)&SupportedClass << FormatExtension;
}

// UObjectExporterT3D::StaticConstructor
void UObjectExporterT3D::StaticConstructor()
{
    SupportedClass = UObject::StaticClass();
    bText = 1;
    new(FormatExtension) FString(L"T3D");
}
