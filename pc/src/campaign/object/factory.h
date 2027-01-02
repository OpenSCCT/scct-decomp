// factory.h -- UFactory, the base of the classes that make objects from files
#ifndef CAMPAIGN_OBJECT_FACTORY_H
#define CAMPAIGN_OBJECT_FACTORY_H

#include "class.h"
#include "object_flags.h"

class ULevel;
class FFeedbackContext;

// VIEW: part of UFactory, to be joined with materials/texture_factory.h. Core.Factory: 0x68 bytes, 27 virtual
// functions. The names of the members are those of Versus and of the class's own properties.
class UFactory : public UObject {
public:
    // 24, 25, 26: an object from a text, from bytes, or from nothing. They return 0 here.
    virtual UObject *FactoryCreateText(ULevel *InLevel, UClass *Class, UObject *InOuter, FName InName, DWORD InFlags,
                                       UObject *Context, const TCHAR *Type, const TCHAR *&Buffer,
                                       const TCHAR *BufferEnd, FOutputDevice *Warn);
    virtual UObject *FactoryCreateBinary(UClass *Class, UObject *InOuter, FName InName, DWORD InFlags,
                                         UObject *Context, const TCHAR *Type, const BYTE *&Buffer,
                                         const BYTE *BufferEnd, FOutputDevice *Warn);
    virtual UObject *FactoryCreateNew(UClass *Class, UObject *InOuter, FName InName, DWORD InFlags,
                                      UObject *Context, FOutputDevice *Warn);

    UClass  *SupportedClass;            // 0x28: what it makes
    UClass  *ContextClass;
    FString  Description;               // 0x30
    FString  InContextCommand;          // 0x3c
    FString  OutOfContextCommand;       // 0x48
    TArrayNoInit<FString> Formats;      // 0x54: an extension and a description, parted by a semicolon
    BITFIELD bCreateNew : 1;            // 0x60: makes an object without a file
    BITFIELD unk_60 : 2;
    BITFIELD bText : 1;                 // reads its file as text
    INT      AutoPriority;              // 0x64: factories below zero are not tried on their own

    UFactory();                         // 0x401c30
    void StaticConstructor();           // 0x400f60
    void Serialize(FArchive &Ar);       // 0x4011c0
    void ParseParms(const TCHAR *Parms);    // 0x3dbdb0, in truth a method of UObject

    DECLARE_LAZY_CLASS_IN(UFactory, L"Core")
};

#endif // CAMPAIGN_OBJECT_FACTORY_H
