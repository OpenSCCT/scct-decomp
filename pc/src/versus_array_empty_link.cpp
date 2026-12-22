// versus_array_empty_link.cpp -- FArray::Empty alone, linked in as context
//
// Never a unit of its own. For callers that need this body beside another file's FArray::AddZeroed;
// versus_core_link.cpp holds the whole set.

typedef int INT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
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
    __declspec(noinline) void Empty(INT ElementSize, INT Slack);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

// FArray::Empty (versus-vd-4550)
void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack) {
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    } else if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

// Retail also calls it from objects built without link-time code generation, which holds it to the
// ordinary member convention. Taking its address has the same effect here.
void (FArray::*GArrayLinkEmpty)(INT, INT) = &FArray::Empty;
