// versus_soft_body_remove_attach.cpp -- detaching actors from a soft body
//
// AESBPatchActor's override of vtable slot 70 (0xe1f40, name invented) and the script native
// AESoftBodyActor::execRemoveAttach (0xe20a0, from the native registration table).
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;

struct FFrame;

class UObject {
public:
    virtual ~UObject();
};

class AActor;
typedef void (UObject::*Native)(FFrame &Stack, void *const Result);
extern Native GNatives[];

struct FFrame {
    void    *VTable;
    void    *Node;
    UObject *Object;
    BYTE    *Code;
    BYTE    *Locals;

    void Step(UObject *Context, void *const Result)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

class FArray {
public:
    INT Num() const { return ArrayNum; }
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
};

#define SLOT(n) virtual void VirtualSlot##n();

// The simulation object of a soft body actor.
class UESoftBody {
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7) SLOT(8) SLOT(9)
    SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15) SLOT(16) SLOT(17) SLOT(18) SLOT(19)
    SLOT(20) SLOT(21) SLOT(22) SLOT(23) SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29)
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38) SLOT(39)
    SLOT(40) SLOT(41) SLOT(42) SLOT(43) SLOT(44) SLOT(45) SLOT(46) SLOT(47) SLOT(48)
    virtual void ActorSlot70(INT A, INT B);     // name invented: forwarded from the actor
    SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54) SLOT(55) SLOT(56)
    virtual void RemoveAttach(AActor *Other);
};
#undef SLOT

// An actor attached to the soft body: 16 bytes.
struct FSoftBodyAttachment {
    AActor *Actor;
    INT     unk_4[3];
};

class AESBPatchActor : public UObject {
public:
    void ActorSlot70(INT A, INT B);

    BYTE        unk_04[0x2f8 - 4];
    UESoftBody *SoftBody;
};

class AESoftBodyActor : public AESBPatchActor {
public:
    void execRemoveAttach(FFrame &Stack, void *const Result);

    TArray<FSoftBodyAttachment> Attached;
};

// AESBPatchActor, vtable slot 70
void AESBPatchActor::ActorSlot70(INT A, INT B)
{
    if (SoftBody)
        SoftBody->ActorSlot70(A, B);
}

// AESoftBodyActor::execRemoveAttach
void AESoftBodyActor::execRemoveAttach(FFrame &Stack, void *const Result)
{
    AActor *Other = 0;
    Stack.Step(Stack.Object, &Other);
    Stack.Code++;
    for (INT i = 0; i < Attached.Num(); i++) {
        if (Attached(i).Actor == Other) {
            Attached.Remove(i);
            break;
        }
    }
    if (SoftBody)
        SoftBody->RemoveAttach(Other);
}
