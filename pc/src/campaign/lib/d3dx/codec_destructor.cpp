// codec_destructor.cpp -- D3DX 9: the end of a pixel codec
#include "pixel_codec.h"

// CD3DXCodec::~CD3DXCodec: gives back the row of converted colours. The class name is that in the vtable this
// destructor installs, as pixel_codec.h has it. The member name is invented.
CD3DXCodec::~CD3DXCodec()
{
    delete[] m_converted;
}
