// class_default_constructor.cpp -- UClass's default constructor
#include "../build.h"
#include "../../unreal_types.h"
#include "field.h"

class UClass;

// An array that starts empty.
template<class T> class TArray {
public:
    TArray() : Data(0), ArrayNum(0), ArrayMax(0) {}

    T   *Data;
    INT  ArrayNum;
    INT  ArrayMax;
};

// A pointer and a count, both cleared by the constructor.
struct FTableHeader {       // name invented
    void *Data;
    INT   Count;

    FTableHeader() : Data(0), Count(0) {}
};

class UStruct : public UField {
public:
    UStruct() {}

    BYTE         unk_30[0xc];
    FTableHeader Script;                // +0x3c: the bytecode
    BYTE         unk_44[0x24];
};

class UState : public UStruct {
public:
    UState() {}

    BYTE         unk_68[0x18];
    FTableHeader FieldHash;             // +0x80: the fields, by name
};

class UClass : public UState {
public:
    UClass() : ClassWithin(&UObject::PrivateStaticClass) {}

    DWORD        ClassFlags;            // +0x88
    UClass      *ClassWithin;           // +0x8c
    INT          ClassConfigName;       // +0x90
    TArray<INT>  unk_94;
    TArray<INT>  NetFields;             // +0xa0
    TArray<BYTE> Defaults;              // +0xac
    BYTE         ClassGuid[0x10];       // +0xb8
    TArray<INT>  unk_c8;
    TArray<INT>  Dependencies;          // +0xd4
    TArray<INT>  PackageImports;        // +0xe0
    TArray<INT>  HideCategories;        // +0xec
    TArray<INT>  unk_f8;
};

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Mem) { return Mem; }

// Scaffolding for the link, not part of the unit: the registration of the class UClass constructs
// through a function like this one (0x3ec10).
void Driver_ClassConstructor(void *X) { new((EInternal *)X) UClass; }
