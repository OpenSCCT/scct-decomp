// ai_controller_constructor.cpp -- how an AEAIController comes into being in given memory
#include "../../object/object.h"

// VIEW: part of AActor and AController, to be joined with actor/actor.h and actor/controllers.h: only the member with a
// constructor of its own is named.
struct FActorInterpolation {
    FActorInterpolation() : m_startValue(0.0f), m_target(0.0f), m_time(1e-8f), m_elapsed(0.0f) {}

    FLOAT m_startValue;
    FLOAT m_target;
    FLOAT m_time;
    FLOAT m_elapsed;
};

class AAIController : public UObject {
public:
    BYTE unk_28[0x1a4];
    FActorInterpolation materStateInterpol;     // 0x1cc
    BYTE unk_1dc[0x718];

    virtual ~AAIController();
};

// VIEW: part of FBSpline, to be joined with math/bspline.h
struct FBSplineCurve {
    FBSplineCurve();                                                                                // 0x400e50

    BYTE unk_0[0x24];
};

// VIEW: part of AEAIController, to be joined with ai_controller.h
class AEAIController : public AAIController {
public:
    FBSplineCurve PatrolSpline;                 // 0x8f4

    AEAIController();
    virtual ~AEAIController();
    static void InternalConstructor(void *Place);
};

// AEAIController::AEAIController (0x2b7720) -- what the compiler makes for the class.
AEAIController::AEAIController() {}

// AEAIController::InternalConstructor (0x2b9b90) -- the class registration makes an object in given memory.
void AEAIController::InternalConstructor(void *Place)
{
    new (Place) AEAIController;
}
