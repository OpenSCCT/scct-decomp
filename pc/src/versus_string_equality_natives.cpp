// versus_string_equality_natives.cpp -- UObject string equality natives
// execEqualEqual_StrStr and execComplementEqual_StrStr. The declarations repeat those of the
// sibling unit versus_vd3_item_0188.cpp, which holds the other string comparison natives.
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;

extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);

class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
};

template <class T> class TArray : public FArray
{
public:
    TArray() {}
    INT Num() const { return ArrayNum; }
};

class FString : public TArray<TCHAR>
{
public:
    FString() {}
    ~FString();                                     // 0x48b0
    FString &operator=(const FString &Other);       // 0x4800
    FString operator+(const TCHAR *Str) const;      // 0x4990
    FString operator+(const FString &Str) const;    // 0xca00
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

class UObject;
struct FFrame;
typedef void (UObject::*Native)(FFrame &TheStack, void *Result);
extern Native GNatives[];                           // 0x10c819d8

class FOutputDevice
{
public:
    virtual void Serialize(const TCHAR *V, INT Event);
};

struct FFrame : public FOutputDevice
{
    void *Node;
    UObject *Object;
    BYTE *Code;
    inline void Step(UObject *Context, void *const Result);
};

class UObject
{
public:
    virtual ~UObject();
    void execEqualEqual_StrStr(FFrame &Stack, void *const Result);
    void execComplementEqual_StrStr(FFrame &Stack, void *const Result);
};

inline void FFrame::Step(UObject *Context, void *const Result)
{
    INT B = *Code++;
    (Context->*GNatives[B])(*this, Result);
}

#define P_GET_STR(var) FString var; Stack.Step(Stack.Object, &var);
#define P_FINISH Stack.Code++;


// UObject::execEqualEqual_StrStr: case-sensitive string equality
void UObject::execEqualEqual_StrStr(FFrame &Stack, void *const Result)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(DWORD *)Result = wcscmp(*A, *B) == 0;
}

// UObject::execComplementEqual_StrStr: string equality that ignores case
void UObject::execComplementEqual_StrStr(FFrame &Stack, void *const Result)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(DWORD *)Result = _wcsicmp(*A, *B) == 0;
}
