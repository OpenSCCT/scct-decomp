// beam_emitter_more.cpp -- UBeamEmitter::CleanUp

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_empty_all.h"

// The slot of the parent's CleanUp.
class UMeshEmitter
{
public:
    virtual void VSlot0();
    void Slot23_9f9030();
    char unk_4[0x4c8];
};

// guess: UBeamEmitter.
class UnnamedEmitter_b0900 : public UMeshEmitter
{
public:
    TArray<INT> ArrayA; // 0x4cc
    TArray<INT> ArrayB; // 0x4d8
    void Slot23_b0900();
};

void UnnamedEmitter_b0900::Slot23_b0900()
{
    ArrayA.Empty();
    ArrayB.Empty();
    UMeshEmitter::Slot23_9f9030();
}
