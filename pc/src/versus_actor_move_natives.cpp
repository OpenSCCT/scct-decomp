// versus_actor_move_natives.cpp -- AActor's script natives that move or turn it
//
// Names come from the Engine native registration table; member offsets from the script class index.

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

#define RESULT_DECL void *const Result

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

extern FVector *GZeroVector_10ccacc0;       // points at the zero vector

struct FFrame;
class __single_inheritance UObject;
class UPrimitive;
class UMaterial;
class ULevel;

typedef void (UObject::*Native)(FFrame &Stack, RESULT_DECL);
extern Native GNatives[];

struct FFrame {
    void *VTable;
    void *Node;
    UObject *Object;
    BYTE *Code;

    void Step(UObject *Context, RESULT_DECL)
    {
        INT B = *Code++;
        (Context->*GNatives[B])(*this, Result);
    }
};

#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class UObject {
public:
    virtual ~UObject();

    BYTE unk_4[0x28 - 0x4];
};

class AActor : public UObject {
public:
    BYTE     unk_28[0xe0 - 0x28];
    FRotator Rotation;                      // +0xe0
    BYTE     unk_ec[0x1a4 - 0xec];
    ULevel  *XLevel;                        // +0x1a4

    ULevel *GetLevel() const { return XLevel; }

    void execMove(FFrame &Stack, RESULT_DECL);
    void execSetRotation(FFrame &Stack, RESULT_DECL);
};

struct FCheckResult {
    FCheckResult *Next;
    AActor       *Actor;
    FVector       Location;
    FVector       Normal;
    UPrimitive   *Primitive;
    FLOAT         Time;
    INT           Item;
    UMaterial    *Material;
    INT           unk_30;
    UBOOL         bNonBlocking;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

class ULevel : public UObject {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0);
};

// AActor::execMove
void AActor::execMove(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Delta);
    P_FINISH;

    FCheckResult Hit(1.f);
    *(UBOOL *)Result = GetLevel()->MoveActor(this, Delta, Rotation, Hit);
}

// AActor::execSetRotation
void AActor::execSetRotation(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(NewRotation);
    P_FINISH;

    FCheckResult Hit(1.f);
    *(UBOOL *)Result = GetLevel()->MoveActor(this, *GZeroVector_10ccacc0, NewRotation, Hit);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_MoveNatives(void (AActor::**Out)(FFrame &, RESULT_DECL))
{
    Escape(GNatives);
    Escape(&GZeroVector_10ccacc0);
    Out[0] = &AActor::execMove;
    Out[1] = &AActor::execSetRotation;
}
