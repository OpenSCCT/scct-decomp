// versus_gui_controller_casts.cpp -- the checked casts to the two menu controller classes that the
// game engine uses
//
// Link-time code generation passes the object in eax.
typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;

class UClass;

class UObject {
public:
    virtual ~UObject();

    BYTE    unk_4[0x20];
    UClass *Class;                      // +0x24

    UBOOL IsA(const UClass *SomeBase) const;
};

class UClass : public UObject {
public:
    UClass *SuperField;                 // +0x28
};

inline UBOOL UObject::IsA(const UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

class UBaseGUIController : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UGUIController : public UBaseGUIController {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Cast: the object as a T, or 0 when it is not one.
template <class T> __declspec(noinline) T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_BaseController(UObject *Object)
{
    Escape(Cast<UBaseGUIController>(Object));
    Escape(Cast<UBaseGUIController>(Object + 1));
}
void Driver_Controller(UObject *Object)
{
    Escape(Cast<UGUIController>(Object));
    Escape(Cast<UGUIController>(Object + 1));
}
