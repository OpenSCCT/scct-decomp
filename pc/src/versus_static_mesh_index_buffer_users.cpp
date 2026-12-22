// versus_static_mesh_index_buffer_users.cpp -- ordinary callers for the index buffer's destructor
//
// Compiled without link-time code generation, as other retail objects that hold an index buffer
// are, so both destructors keep their ordinary convention.
template <class T> class TArray {
public:
    ~TArray();
};
class FRawIndexBuffer {
public:
    ~FRawIndexBuffer();
};

// Scaffolding for the link, not part of any unit.
void DestroyIndexBuffer(FRawIndexBuffer *Buffer, TArray<unsigned short> *Indices)
{
    Buffer->~FRawIndexBuffer();
    Indices->~TArray();
}
void (*GDestroyIndexBuffer)(FRawIndexBuffer *, TArray<unsigned short> *) = &DestroyIndexBuffer;
