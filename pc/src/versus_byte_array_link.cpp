// versus_byte_array_link.cpp -- the byte array's destructor, linked in as context
//
// The body follows the unit versus-vd-147e0. Never a unit of its own; noinline stands for the
// callers this link does not have.

typedef int INT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

class FArray {
public:
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class TByteArray : public FArray {
public:
    __declspec(noinline) ~TByteArray();
};

// TByteArray::~TByteArray
TByteArray::~TByteArray()
{
    Remove(0, ArrayNum, sizeof(BYTE));
}
