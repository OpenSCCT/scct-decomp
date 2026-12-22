// versus_magma_object_factory.cpp -- creating the object that a Magma handler hands out
// (Versus 0x14c0a0).

typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef unsigned short TCHAR;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
};
extern FMalloc *GMalloc;
extern const TCHAR GMagmaAllocTag[];

class OwnedObject_150910;

// The object with the vtable at 0x30330c, named as where its destructor is recorded (0x150910).
// It owns another object.
class UnnamedClass_150910 {
public:
    UnnamedClass_150910() : Child(0) {}
    virtual ~UnnamedClass_150910();

    static void *operator new(UINT Size) { return GMalloc->Malloc(Size, GMagmaAllocTag); }
    static void operator delete(void *Ptr);

    OwnedObject_150910 *Child;                                  // 0x04
};

// The handler registered at 0x2a1880 (invented name).
class FMagmaObjectHandler {
public:
    virtual ~FMagmaObjectHandler();
    virtual UnnamedClass_150910 *CreateObject();
};

// FMagmaObjectHandler::CreateObject (invented name): slot 1 of the handler.
UnnamedClass_150910 *FMagmaObjectHandler::CreateObject()
{
    return new UnnamedClass_150910;
}
