// versus_skeletal_lod_users.cpp -- an ordinary caller of the index buffer's destructor, as context
//
// Compiled without /GL. The executable destroys index buffers from ordinary objects too, which
// keeps the object in ecx.
class FRawIndexBuffer {
public:
    ~FRawIndexBuffer();
};

void DestroyIndexBuffer(FRawIndexBuffer *Buffer) { Buffer->~FRawIndexBuffer(); }
