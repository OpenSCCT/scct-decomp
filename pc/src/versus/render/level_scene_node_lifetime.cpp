// level_scene_node_lifetime.cpp -- FLevelSceneNode: how the view of a level begins
typedef unsigned long DWORD;
typedef int INT;

inline void *operator new(unsigned int, void *Mem) { return Mem; }

class UModel
{
public:
    char unk_0[0xd8];
    INT NumSurfs;                              // +0xd8
    void BuildRenderData();
};

class ULevel
{
public:
    char unk_0[0x13c];
    UModel *Model;  // +0x13c
    char unk_140[0x4ae0 - 0x140];
    INT Ready;      // +0x4ae0
};
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall PrepareLevel(ULevel *Level);

class APlayerController
{
public:
    char unk_0[0x1a4];
    ULevel *XLevel;             // +0x1a4
};

class UViewport
{
public:
    char unk_0[0x30];
    APlayerController *Actor;          // +0x30
};

// The part of a scene node behind the vtable.
class FSceneNode
{
public:
    UViewport *Viewport;    // +0x04
    void *RenderTarget;     // +0x08
    INT Parent;             // +0x0c
    INT Recursion;          // +0x10
    FSceneNode(void *InRenderTarget, UViewport *InViewport)
    {
        Parent = 0;
        Viewport = InViewport;
        RenderTarget = InRenderTarget;
        Recursion = 0;
    }
    ~FSceneNode();
};

class FLevelSceneNode : public FSceneNode
{
public:
    char unk_14[0x1bc - 0x14];
    ULevel *Level;      // +0x1bc
    UModel *Model;      // +0x1c0
    INT ViewActor;      // +0x1c4
    INT ViewZone;       // +0x1c8
    INT InvisibleZone;  // +0x1cc
    INT unk_1d0;        // +0x1d0
    FLevelSceneNode(void *InRenderTarget, UViewport *InViewport);
    virtual ~FLevelSceneNode();
    virtual void Slot1();
};

// FLevelSceneNode::FLevelSceneNode
FLevelSceneNode::FLevelSceneNode(void *InRenderTarget, UViewport *InViewport)
    : FSceneNode(InRenderTarget, InViewport)
{
    Level = InViewport->Actor->XLevel;
    Model = Level->Model;
    ViewZone = -1;
    InvisibleZone = -1;
    ViewActor = 0;
    unk_1d0 = 0;
    if (Model->NumSurfs == 0)
        Model->BuildRenderData();
    if (Level->Ready == 0)
        PrepareLevel(Level);
}

// Scaffolding for the link, not part of the unit.
void Opaque(void *);
__declspec(noinline) void UModel::BuildRenderData() { Opaque(this); Opaque(&NumSurfs); }
void Driver_115450(void *Mem, void *InRenderTarget, UViewport *InViewport)
{
    new (Mem) FLevelSceneNode(InRenderTarget, InViewport);
}
