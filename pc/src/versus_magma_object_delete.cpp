// versus_magma_object_delete.cpp -- how the objects of the Magma system give back their memory

typedef unsigned short TCHAR;
typedef unsigned int UINT;
typedef unsigned long DWORD;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;
extern const TCHAR GMagmaAllocTag[];

// The base of the Magma system's objects, named as in versus_vd8_item_0090.cpp.
class FMagmaAllocBase_14c100 {
public:
    static void *operator new(UINT Size) { return GMalloc->Malloc(Size, GMagmaAllocTag); }
    static void operator delete(void *Ptr);
};

// 0x14c0f0: FMagmaAllocBase_14c100::operator delete
void FMagmaAllocBase_14c100::operator delete(void *Ptr)
{
    GMalloc->Free(Ptr);
}

// Scaffolding for the link, not part of the unit.
// The delete runs when the constructor of a new object throws.
class FMagmaThrowing : public FMagmaAllocBase_14c100 {
public:
    FMagmaThrowing(int InValue);
    int Value;
};
void *Driver_MagmaDelete(int Value)
{
    return new FMagmaThrowing(Value);
}
void *Driver_MagmaDeleteAgain(int Value)
{
    return new FMagmaThrowing(Value + 1);
}
