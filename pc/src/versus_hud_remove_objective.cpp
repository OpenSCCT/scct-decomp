// versus_hud_remove_objective.cpp -- SBase.SHud RemoveObjective script native
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;

enum { INDEX_NONE = -1 };

class UObject;
struct FFrame;

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *V, INT Event) = 0;
};

class UObject {
};

typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];

struct FFrame : public FOutputDevice {
    void *Node;
    UObject *Object;
    BYTE *Code;
    BYTE *Locals;
    void Step(UObject *Context, void *const Result)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

class FArray {
public:
    void Remove(INT Index, INT Count, INT ElementSize);

protected:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    INT FindItemIndex(const T &Item) const
    {
        for (INT Index = 0; Index < ArrayNum; Index++)
            if ((*this)(Index) == Item)
                return Index;
        return INDEX_NONE;
    }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
};

// SBase.SHud as far as this native reads it.
class ASHud {
public:
    virtual ~ASHud();
    void execRemoveObjective(FFrame &Stack, void *const Result);

    BYTE unk_4[0x520];
    TArray<UObject *> unk_524;
};

#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// ASHud::execRemoveObjective
// guess: the parameter and the array elements are object references; the image shows only
// four-byte values compared for equality.
void ASHud::execRemoveObjective(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(UObject, Objective);
    P_FINISH;
    INT Index = unk_524.FindItemIndex(Objective);
    if (Index != INDEX_NONE)
        unk_524.Remove(Index);
}
