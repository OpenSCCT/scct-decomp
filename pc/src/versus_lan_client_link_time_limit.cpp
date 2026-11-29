// versus_lan_client_link_time_limit.cpp -- SBase.SLANClientLink getTimeLimit script native
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;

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

// One 0xa8-byte entry of the table the global at image offset 0x39cf4c points to; only the
// value this native returns is identified.
struct UnkType_39CF4C {
    BYTE unk_0[0x8];
    INT unk_8;
    BYTE unk_c[0x9c];
};
extern UnkType_39CF4C *unk_39cf4c;

// SBase.SLANClientLink as far as this native reads it.
class ASLANClientLink {
public:
    virtual ~ASLANClientLink();
    void execgetTimeLimit(FFrame &Stack, void *const Result);

    BYTE unk_4[0x328];
    INT unk_32c;
};

#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// ASLANClientLink::execgetTimeLimit
void ASLANClientLink::execgetTimeLimit(FFrame &Stack, void *const Result)
{
    P_GET_INT(Index);
    P_FINISH;
    if (Index < unk_32c)
        *(INT *)Result = unk_39cf4c[Index].unk_8;
    else
        *(INT *)Result = 0;
}
