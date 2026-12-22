// versus_save_package_users.cpp -- ordinary callers of what saving a package calls
//
// Context for the link, never a unit of its own. Retail calls these functions from objects that were
// compiled without /GL as well, which holds them to their declared calling convention. This file is
// compiled without /GL and stands for those callers.

typedef int INT;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;

INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

class FArray {
public:
    ~FArray();
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    ~TArray();
    void Remove(INT Index, INT Count);
};

// UseCallees: name and body are ours
void UseCallees(FArray &Array, TArray<TCHAR> &Text, TArray<BYTE> &Bytes, TCHAR *Buffer)
{
    Array.Remove(1, 2, 3);
    Array.Empty(1, 2);
    Array.~FArray();
    Text.Remove(1, 2);
    Text.~TArray();
    Bytes.~TArray();
    appSprintf(Buffer, Buffer, 1);
}
