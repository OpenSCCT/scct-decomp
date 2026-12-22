// versus_check_result_default.cpp -- the default constructor of a check result
//
// It leaves the result itself unset and clears only the material, an unknown word and the flag for
// a trace that goes on. ASBasePawn::CheckFence (0x1ceb90) builds an array with it.
#include "versus_build.h"
#include "unreal_types.h"

class AActor;
class UPrimitive;
class UMaterial;

struct FVector { FLOAT X, Y, Z; };

struct FCheckResult {
    FCheckResult();

    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
    UPrimitive *Primitive;              // +0x20
    FLOAT Time;
    INT Item;
    UMaterial *Material;                // +0x2c
    INT unk_30;
    UBOOL bNonBlocking;                 // +0x34
};

// FCheckResult::FCheckResult
FCheckResult::FCheckResult()
    : Material(0), unk_30(0), bNonBlocking(0)
{
}
