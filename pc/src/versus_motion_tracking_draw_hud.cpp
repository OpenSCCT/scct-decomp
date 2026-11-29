// versus_motion_tracking_draw_hud.cpp -- SBase.SMotionTrackingVision DrawHUD script native
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;

class UObject;
struct FFrame;
class ASMotionTrackingVision;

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

// The parameter types are read from the call in execDrawHUD; their names are not known.
class UCanvas {
public:
    void RenderMotionTracking(INT A0, ASMotionTrackingVision *A1, INT A2);
};

// The two objects execDrawHUD reads one value from; their classes are not identified.
struct UnkType_1a0 {
    BYTE unk_0[0x3b0];
    INT unk_3b0;
};

struct UnkType_304 {
    BYTE unk_0[0x52c];
    INT unk_52c;
};

// SBase.SMotionTrackingVision, as far as execDrawHUD reads it.
class ASMotionTrackingVision {
public:
    virtual ~ASMotionTrackingVision();
    void execDrawHUD(FFrame &Stack, void *const Result);

    BYTE unk_4[0x19c];
    UnkType_1a0 *unk_1a0;
    BYTE unk_1a4[0x160];
    UnkType_304 *unk_304;
};

#define P_GET_OBJECT(Cls, Var) Cls *Var = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// ASMotionTrackingVision::execDrawHUD
void ASMotionTrackingVision::execDrawHUD(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(UCanvas, Canvas);
    P_FINISH;
    Canvas->RenderMotionTracking(unk_304->unk_52c, this, unk_1a0->unk_3b0);
}
