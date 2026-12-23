// vertex_mesh_array_users.cpp -- a caller compiled without link-time code generation
//
// Never a unit. The program's other objects call these destructors too, which holds them to the
// ordinary member convention.
#include "../core/containers.h"

typedef int INT;

class FRawIndexBuffer {
public:
    ~FRawIndexBuffer();
};

void Driver_ArrayUsers(FArray *Array, TArray<INT> *Integers, FRawIndexBuffer *Indices)
{
    Array->FArray::~FArray();
    Integers->TArray<INT>::~TArray();
    Indices->FRawIndexBuffer::~FRawIndexBuffer();
}
