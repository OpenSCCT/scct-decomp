// Skeletal mesh instance: copies the playing animation of one channel to another.
// The function name is invented from what it does. Channels of the pawns are copied in pairs with it.
typedef unsigned char BYTE;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef int INT;
typedef float FLOAT;

struct FName {
    INT Index;
};

struct MeshAnimChannel {                // 0x90 bytes
    BYTE unk_0[4];
    INT MeshAnimIndex;                  // 0x04
    FName AnimSequence;                 // 0x08
    FLOAT AnimRate;                     // 0x0c
    FLOAT AnimFrame;                    // 0x10
    FLOAT AnimLast;                     // 0x14
    UBOOL bAnimFinished;                // 0x18
    UBOOL bAnimLoop;                    // 0x1c
    FLOAT OrigRate;                     // 0x20
    BYTE unk_24[8];
    FLOAT TweenRate;                    // 0x2c
    FLOAT LastRate;                     // 0x30
    UBOOL bNotifies;                    // 0x34
    FLOAT unk_38;                       // 0x38
    BYTE unk_3c[0x50 - 0x3c];
    FLOAT CurrentAlpha;                 // 0x50
    BYTE unk_54[8];
    FLOAT unk_5c;                       // 0x5c
    FLOAT unk_60;                       // 0x60
    BYTE unk_64[0x90 - 0x64];
};

template <class T> class TArray {
public:
    T &operator()(INT i) { return Data[i]; }
    INT Num() const { return ArrayNum; }

    T *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class USkeletalMeshInstance {
public:
    UBOOL ValidateAnimChannel(INT Channel);
    // noinline stands for the callers this link does not have.
    __declspec(noinline) void CopyAnimation(INT SrcChannel, INT DestChannel);

    BYTE unk_0[0x100];
    TArray<MeshAnimChannel> Channels;   // 0x100
};

// 0xc0120
void USkeletalMeshInstance::CopyAnimation(INT SrcChannel, INT DestChannel)
{
    if (SrcChannel < 0 || SrcChannel >= Channels.Num() || DestChannel < 0)
        return;
    if (!ValidateAnimChannel(DestChannel))
        return;
    MeshAnimChannel &Src = Channels(SrcChannel);
    MeshAnimChannel &Dest = Channels(DestChannel);
    Dest.AnimSequence = Src.AnimSequence;
    Dest.MeshAnimIndex = Src.MeshAnimIndex;
    Dest.AnimRate = Src.AnimRate;
    Dest.OrigRate = Src.OrigRate;
    Dest.AnimFrame = Src.AnimFrame;
    Dest.CurrentAlpha = Src.CurrentAlpha;
    Dest.AnimLast = Src.AnimLast;
    Dest.bNotifies = Src.bNotifies;
    Dest.TweenRate = Src.TweenRate;
    Dest.LastRate = Src.LastRate;
    Dest.bAnimFinished = Src.bAnimFinished;
    Dest.bAnimLoop = Src.bAnimLoop;
    Dest.unk_38 = Src.unk_38;
    Dest.unk_60 = Src.unk_60;
    Dest.unk_5c = Src.unk_5c;
}

// Scaffolding for the link, not part of the unit.
void Driver_CopyAnimation(USkeletalMeshInstance *Instance)
{
    Instance->CopyAnimation(5, 10);
    Instance->CopyAnimation(6, 11);
    Instance->CopyAnimation(5, 12);
    Instance->CopyAnimation(8, 13);
    Instance->CopyAnimation(7, 12);
    Instance->CopyAnimation(4, 9);
}
