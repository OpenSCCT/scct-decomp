// versus_vertex_mesh_array_users.cpp -- a caller compiled without link-time code generation
//
// Never a unit. The program's other objects call these destructors too, which holds them to the
// ordinary member convention.
typedef int INT;

class FArray {
public:
    ~FArray();
};
template <class T> class TArray : public FArray {
public:
    ~TArray();
};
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
