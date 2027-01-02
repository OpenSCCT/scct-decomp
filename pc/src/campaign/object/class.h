// class.h -- UClass, and what needs it: IsA, Cast, FindObject and ConstructObject
#ifndef CAMPAIGN_OBJECT_CLASS_H
#define CAMPAIGN_OBJECT_CLASS_H

#define UNREAL_CLASS_H                  // this header takes the place of unreal_class.h

#include "../core/guid.h"
#include "field.h"

// UClass::ClassFlags. The names are open where the code shows no more than the value.
enum {
    CLASS_Abstract      = 0x0001,       // unproved
    ClassFlag_00004000  = 0x4000        // suppresses the class default object
};

// A class this one was compiled against. The class and both numbers are stored with it.
struct FDependency {
    UClass *Class;
    UBOOL   Deep;                       // unproved
    DWORD   ScriptTextCRC;              // unproved

    FDependency() {}
    FDependency(UClass *InClass, UBOOL InDeep);                     // 0x3e5110

    friend FArchive &operator<<(FArchive &Ar, FDependency &Dependency); // 0x3e44b0
};

// Core.Class: 0x2e0 bytes, 35 virtual functions (table at 0x11133468)
class UClass : public UState {
public:
    // Constructs an object of the class over memory that holds its defaults, and sets up its script variables.
    typedef void (*ConstructorType)(void *);
    typedef void (UObject::*StaticConstructorType)();

    UClass();
    UClass(ENativeConstructor, INT InSize, DWORD InClassFlags, FGuid InGuid, const TCHAR *InName,
           const TCHAR *InPackageName, const TCHAR *InConfigName, DWORD InFlags, ConstructorType InClassConstructor,
           StaticConstructorType InClassStaticConstructor);     // 0x3e6240
    virtual ~UClass() { ConditionalDestroy(); }

    void PostLoad();                                    // 0x3e4490
    void Destroy();                                     // 0x3e5050
    void Serialize(FArchive &Ar);                       // 0x3e5860
    void Register();                                    // 0x3e4ef0
    void Bind();                                        // 0x3e43f0
    UBOOL MergeBools();                                 // 0x3e5f10
    UStruct *GetInheritanceSuper();                     // 0x3e5f20
    void Link(FArchive &Ar, UBOOL Props);               // 0x3e74f0
    const TCHAR *GetNameCPP();                          // 0x3e5f30

    DWORD                 ClassFlags;
    INT                   unk_288;              // set to 0 when the class has been loaded
    UClass               *ClassWithin;          // the class its objects must lie in
    FName                 ClassConfigName;      // the configuration file
    TSArray<FDependency>  Dependencies;
    TSArray<BYTE>         Defaults;             // the default object: the default values of all properties
    ConstructorType       ClassConstructor;
    StaticConstructorType ClassStaticConstructor;
    TSArray<INT>          unk_2ac;              // the element type is open
    TSArray<FName>        HideCategories;       // 0x2b4, searched for the category of a property at 0x194f0 and 0x1ad70
    TSArray<FName>        PackageImports;       // 0x2bc, unproved
    FString               DefaultPropText;      // the source text of the default values
    FGuid                 ClassGuid;

    UClass *GetSuperClass() const { return (UClass *)SuperField; }
    UObject *GetDefaultObject() const
    {
        return (ClassFlags & ClassFlag_00004000) ? 0 : (UObject *)Defaults.Data;
    }

    DECLARE_LAZY_CLASS_IN(UClass, L"Core")
};

inline FArchive &operator<<(FArchive &Ar, FDependency &Dependency)
{
    return Ar << Dependency.Class << Dependency.Deep << Dependency.ScriptTextCRC;
}

// UObject::IsA: whether the object's class is SomeBase or derives from it
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->GetSuperClass())
        if (TempClass == SomeBase)
            return 1;
    return SomeBase == 0;
}

// The object as a T, or 0 when it is not one.
template<class T> T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : 0;
}

// Finds an object of class T by its name. Unproved.
template<class T> T *FindObject(UObject *Outer, const TCHAR *Name, UBOOL ExactClass = 0)
{
    return (T *)UObject::StaticFindObject(T::StaticClass(), Outer, Name, ExactClass);
}

// Loads an object of class T from its package. Unproved.
template<class T> T *LoadObject(UObject *Outer, const TCHAR *Name, const TCHAR *Filename, DWORD LoadFlags,
                                void *Sandbox)
{
    return (T *)UObject::StaticLoadObject(T::StaticClass(), Outer, Name, Filename, LoadFlags, Sandbox);
}

// Makes an object of class T, in the transient package when no owner is given (AESwingingDoor::PostBeginPlay, 0x33da10).
template<class T> T *ConstructObject(UClass *Class, UObject *Outer = (UObject *)-1, FName Name = NAME_None,
                                     DWORD SetFlags = 0)
{
    if (Outer == (UObject *)-1)
        Outer = UObject::GetTransientPackage();
    return (T *)UObject::StaticConstructObject(Class, Outer, Name, SetFlags);
}

// The default object of class T. Unproved.
template<class T> T *GetDefault()
{
    return (T *)T::StaticClass()->GetDefaultObject();
}

#endif // CAMPAIGN_OBJECT_CLASS_H
