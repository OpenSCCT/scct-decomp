// field.h -- UField, a named part of a script type: a property, a function, a state, an enumeration
#ifndef VERSUS_OBJECT_FIELD_H
#define VERSUS_OBJECT_FIELD_H

#include "object.h"

class UField : public UObject {
public:
    UField *SuperField;     // what it extends or overrides, or 0
    UField *Next;           // the next field of the same type

    UField() {}
    UField(UField *InSuperField) : SuperField(InSuperField) {}
    void InitNative(ENativeConstructor, UClass *InClass, FName InName, FName InPackageName, DWORD InFlags,
        UField *InSuperField);
    static void InternalConstructor(void *Mem);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    virtual ~UField();
    virtual void PostLoad();
    virtual void Serialize(FArchive &Ar);
    virtual void Register();
    virtual void AddCppProperty(UProperty *Property);
    virtual UBOOL MergeBools();
    virtual void Bind();
    virtual UClass *GetOwnerClass();
    virtual INT GetPropertiesSize();

    UField *GetOuterUField() const { return static_cast<UField *>(GetOuter()); }
};

#endif // VERSUS_CORE_FIELD_H
