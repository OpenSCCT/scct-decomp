// Work item 0397: AProjector editor/attachment virtuals (RVA 0xa7850-0xa78ea).
// Slot names follow Unreal Engine 2 AProjector (PostEditChange -> Detach(1); Attach()).
// VirtualSlotN entries stand for engine virtual methods not used here.
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef int INT;

struct FVector { FLOAT X, Y, Z; };

class AActor
{
public:
    virtual ~AActor();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent();
    virtual void ProcessDelegate();
    virtual void ProcessState();
    virtual void ProcessRemoteFunction();
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize();
    virtual void VirtualSlot11();
    virtual void GotoState();
    virtual void GotoLabel();
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void VirtualSlot17();
    virtual void ScriptConsoleExec();
    virtual void Register();
    virtual void LanguageChange();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void GetOptimizedRepList();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void Tick();
    virtual void PostEditMove();
    virtual void PostEditLoad();
    virtual void PreRaytrace();
    virtual void PostRaytrace();
    virtual void VirtualSlot34();
    virtual void PreNetReceive();
    virtual void PostNetReceive();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void ShouldTickInEntry();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void PostScriptDestroyed();
    virtual void ShouldTrace();
    virtual void GetPrimitive();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void SetBase();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void IsNetRelevantFor();
    virtual void VirtualSlot58();
    virtual void SetZone(UBOOL bTest, UBOOL bForceRefresh);
    virtual void SetVolumes();
    virtual void VirtualSlot61();
    virtual void PostBeginPlay();
    virtual void setPhysics();
    virtual void performPhysics();
    virtual void BoundProjectileVelocity();
    virtual void processHitWall();
    virtual void processLanded();
    virtual void physFalling();
    virtual void FindSlopeRotation();
    virtual void VirtualSlot70();
    virtual void stepUp();
    virtual void VirtualSlot72();
    virtual void PlayAnim();
    virtual void PlayAnimAfter();
    virtual void VirtualSlot75();
    virtual void EndRootMotion();
    virtual void VirtualSlot77();
    virtual void Attach();
    virtual void Detach(UBOOL bForce);

    char Pad004[0x7C];
    FVector Location;            // 0x80
};

class AProjector : public AActor
{
public:
    void PostEditChange();
    void PostEditMove();
    void PostEditLoad();

    char Pad08C[0x438 - 0x8C];
    FVector OldLocation;         // 0x438
};

// RVA 0xa7850
void AProjector::PostEditChange()
{
    AActor::PostEditChange();
    Detach(1);
    Attach();
}

// RVA 0xa7870
void AProjector::PostEditMove()
{
    if (OldLocation.X != Location.X || OldLocation.Y != Location.Y || OldLocation.Z != Location.Z)
    {
        Detach(1);
        Attach();
    }
}

// RVA 0xa78d0
void AProjector::PostEditLoad()
{
    SetZone(0, 0);
    Attach();
}
