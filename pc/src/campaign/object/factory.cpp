// factory.cpp -- UFactory: its properties, and the references it holds
#include "factory.h"
#include "field.h"

// Marks the constructors of properties that stand for members of a C++ class.
enum ECppProperty { EC_CppProperty };
#define CPP_PROPERTY(Member) EC_CppProperty, (BYTE *)&(Member) - (BYTE *)this

// VIEW: parts of UProperty, UStrProperty and UArrayProperty, to be joined with property.h. There the default
// constructor of UProperty is in line. Retail calls it here, at 0x3e9f70.
class UProperty : public UField {
public:
    UProperty();
    UProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags, const TCHAR *Text5 = 0);
    virtual ~UProperty();

    BYTE unk_34[0x54 - 0x34];
};

class UStrProperty : public UProperty {
public:
    UStrProperty() {}
    UStrProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags) {}
    virtual ~UStrProperty();

    DECLARE_LAZY_CLASS_IN(UStrProperty, L"Core")
};

class UArrayProperty : public UProperty {
public:
    UArrayProperty(ECppProperty, INT InOffset, const TCHAR *InCategory, DWORD InFlags)
        : UProperty(EC_CppProperty, InOffset, InCategory, InFlags) {}
    virtual ~UArrayProperty();

    UProperty *Inner;           // the property of one element

    DECLARE_LAZY_CLASS_IN(UArrayProperty, L"Core")
};

// UFactory::StaticConstructor: declares the properties that a factory written in script fills in
void UFactory::StaticConstructor()
{
    new (GetClass(), L"Description", RF_Public) UStrProperty(CPP_PROPERTY(Description), L"", 0);
    new (GetClass(), L"InContextCommand", RF_Public) UStrProperty(CPP_PROPERTY(InContextCommand), L"", 0);
    new (GetClass(), L"OutOfContextCommand", RF_Public) UStrProperty(CPP_PROPERTY(OutOfContextCommand), L"", 0);
    UArrayProperty *FormatsProperty =
        new (GetClass(), L"Formats", RF_Public) UArrayProperty(CPP_PROPERTY(Formats), L"", 0);
    FormatsProperty->Inner = new (FormatsProperty, L"StrProperty0", RF_Public) UStrProperty;
}

// UFactory::Serialize: only the walk that looks for references needs these
void UFactory::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (!Ar.IsLoading() && !Ar.IsSaving())
        Ar << SupportedClass << ContextClass;
}

// UFactory::UFactory
UFactory::UFactory()
{
}
