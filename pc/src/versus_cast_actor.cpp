// versus_cast_actor.cpp -- Cast<AActor> as a function of its own (0xe1b00)
typedef unsigned char BYTE;
typedef unsigned long DWORD;
typedef DWORD UBOOL;

class UClass;

class UObject {
public:
    UClass *GetClass() const { return Class; }
    UBOOL IsA(UClass *SomeBase) const;

    BYTE    unk_00[0x24];
    UClass *Class;
};

class UClass : public UObject {
public:
    UClass *GetSuperClass() const { return SuperField; }

    UClass *SuperField;
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->GetSuperClass())
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

class AActor : public UObject {
public:
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static UClass PrivateStaticClass;
};

// Cast<T>
template <class T> __declspec(noinline) T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CastActor(UObject *First, UObject *Second)
{
    Escape(Cast<AActor>(First));
    Escape(Cast<AActor>(Second));
}
