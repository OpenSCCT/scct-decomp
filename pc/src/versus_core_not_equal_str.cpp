// versus_core_not_equal_str.cpp -- UObject string != script native (Core)
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;

extern "C" __declspec(dllimport) int __cdecl wcscmp(const TCHAR *, const TCHAR *);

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
    ~FString();
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

class UObject;
struct FFrame;
typedef void (UObject::*Native)(FFrame &TheStack, void *Result);
extern Native GNatives[];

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
    void execNotEqual_StrStr(FFrame &Stack, void *const Result);
};

inline void FFrame::Step(UObject *Context, void *const Result)
{
    INT B = *Code++;
    (Context->*GNatives[B])(*this, Result);
}

#define P_GET_STR(var) FString var; Stack.Step(Stack.Object, &var);
#define P_FINISH Stack.Code++;

// UObject::execNotEqual_StrStr
void UObject::execNotEqual_StrStr(FFrame &Stack, void *const Result)
{
    P_GET_STR(A);
    P_GET_STR(B);
    P_FINISH;
    *(DWORD *)Result = wcscmp(*A, *B) != 0;
}
