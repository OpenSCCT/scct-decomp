// w4_item_0003.cpp -- AActor::PlayAnimAfter and AActor::execPlayAnimAfter (Versus)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../level/primitive.h"
#include "actor.h"
#include "../script/frame.h"

struct FGuid;


#define P_GET_UBOOL(Var) DWORD Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT(Var) FLOAT Var = 0.0f; Stack.Step(Stack.Object, &Var)
#define P_GET_FLOAT_OPTX(Var, Def) FLOAT Var = Def; Stack.Step(Stack.Object, &Var)
#define P_GET_NAME(Var) FName Var; Var.Index = 0; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

class UMeshInstance;

class UMesh : public UPrimitive {
public:
    virtual ~UMesh();
    virtual void VirtualSlot30();

    BYTE unk_50[0x4];

    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class UMeshInstance : public UPrimitive {
public:
    virtual ~UMeshInstance();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void PlayAnimAfter(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime,
                               UBOOL bLoop, UBOOL bBackwards);
};

// AActor::PlayAnimAfter
void AActor::PlayAnimAfter(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime, UBOOL bLoop,
                           UBOOL bBackwards)
{
    if (Mesh) {
        Mesh->MeshGetInstance(this);
        MeshInstance->PlayAnimAfter(Channel, Sequence, Rate, TweenTime, bLoop, bBackwards);
    }
}

// AActor::execPlayAnimAfter
void AActor::execPlayAnimAfter(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(Sequence);
    P_GET_FLOAT_OPTX(Rate, 1.0f);
    P_GET_FLOAT(TweenTime);
    P_GET_INT(Channel);
    P_GET_UBOOL(bBackwards);
    P_FINISH;
    PlayAnimAfter(Channel, Sequence, Rate, TweenTime, 0, bBackwards);
}
