// versus_pawn_unk_1d65e0.cpp -- the pawn's pending move and turn at RVA 0x1d65e0

typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    UBOOL operator!=(const FVector &V) const { return X != V.X || Y != V.Y || Z != V.Z; }
    UBOOL IsZero() const;
};

struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
};

struct FCheckResult {
    BYTE unk_0[0x38];

    FCheckResult(FLOAT InTime = 1.0f, FCheckResult *InNext = 0);
};

extern const FVector &GMath_Zero;

class AActor;

class ULevel {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL bTest = 0, UBOOL bIgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bExtra = 0);
    UBOOL FarMoveActor(AActor *Actor, const FVector &DestLocation, UBOOL bTest = 0,
                       UBOOL bNoCheck = 0, UBOOL bAttachedMove = 0);
};

// The split of these members between AActor, APawn and ASBasePawn is not recovered.
class AActor {
public:
    BYTE    unk_0[0x8c];
    FVector unk_8c;
    BYTE    unk_98[0x10c];
    ULevel *XLevel;
};

class ASBasePawn : public AActor {
public:
    BYTE    unk_1a8[0x136];
    BYTE    unk_2de;
    BYTE    unk_2df[0x9d];
    FVector unk_37c;
    INT     unk_388;
    BYTE    unk_38c[0x130];
    FVector unk_4bc;
    FVector unk_4c8;
    BYTE    unk_4d4[0x170];
    INT     unk_644;
    BYTE    unk_648[0x4a8];
    DWORD   unk_af0;

    void sub_1d65e0();
};

// ASBasePawn::sub_1d65e0
void ASBasePawn::sub_1d65e0()
{
    if (unk_2de < 3) {
        return;
    }
    if (unk_4c8 != FVector(0.0f, 0.0f, 0.0f)) {
        unk_8c = unk_4c8;
        unk_4c8 = GMath_Zero;
    }
    if (unk_4bc != FVector(0.0f, 0.0f, 0.0f) || unk_644 != 0) {
        if (!(unk_af0 & 0x800)) {
            FCheckResult Hit(1.0f);
            XLevel->MoveActor(this, GMath_Zero, FRotator(0, unk_644 + unk_388, 0), Hit);
            if (!unk_4bc.IsZero()) {
                XLevel->FarMoveActor(this, unk_37c + unk_4bc, 0, 1, 1);
            }
        } else {
            FCheckResult Hit(1.0f);
            XLevel->MoveActor(this, GMath_Zero, FRotator(0, unk_388, 0), Hit);
            XLevel->FarMoveActor(this, unk_37c, 0, 1, 1);
        }
        unk_af0 &= ~0x800;
    }
}
