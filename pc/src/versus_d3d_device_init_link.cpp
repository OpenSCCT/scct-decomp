// versus_d3d_device_init_link.cpp -- what the Direct3D device's start calls, linked in as context
//
// Never a unit of its own. The body follows the unit versus-vd-121c0; noinline stands for the
// callers this link does not have.
#include "versus_build.h"
#include "unreal_types.h"

const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);

// ParseParam
__declspec(noinline) UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream) {
        while ((Start = appStrfind(Start + 1, Param)) != 0) {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}
