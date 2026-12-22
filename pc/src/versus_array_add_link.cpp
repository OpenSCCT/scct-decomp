// versus_array_add_link.cpp -- FArray::Add as link context, free for the linker to inline
//
// versus_core_link.cpp keeps FArray::Add out of line everywhere. Some functions hold one inlined
// copy beside a call. This copy of the recorded body (0x44e0, versus-array-add) has no noinline,
// and its address is taken once, so that the linker decides at each call as it did for retail.
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned short TCHAR;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    INT Add(INT Count, INT ElementSize);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

// FArray::Add (0x44e0)
INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ArrayAddEscape()
{
    INT (FArray::*AddFunction)(INT, INT) = &FArray::Add;
    Escape(&AddFunction);
}
