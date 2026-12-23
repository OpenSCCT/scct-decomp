// index_buffer_users.cpp -- an ordinary caller of the index buffer's destructor
//
// Compiled without /GL. Retail destroys index buffers from ordinary code too, which leaves the
// object in ecx where unwind code passes it.
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "../particles/beam_emitter_render_types.h"

void DestroyIndexBuffer(FRawIndexBuffer *Buffer) { Buffer->~FRawIndexBuffer(); }
