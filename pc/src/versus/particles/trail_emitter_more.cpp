// trail_emitter_more.cpp -- UTrailEmitter::CleanUp
// The class name is a placeholder.

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_empty_all.h"

class UMeshEmitter {
public:
    void Slot23_f9030();
};

class UnnamedEmitter_c42e0 : public UMeshEmitter {
public:
    char unk_0[0x3f8];
    FArray ArrayA; // 0x3f8
    FArray ArrayB; // 0x404
    void Slot23_c42e0();
};

void UnnamedEmitter_c42e0::Slot23_c42e0()
{
    UMeshEmitter::Slot23_f9030();
    ArrayA.Empty();
    ArrayB.Empty();
}
