// render_resource.h -- what the render device can keep a copy of
#ifndef VERSUS_RENDER_RENDER_RESOURCE_H
#define VERSUS_RENDER_RENDER_RESOURCE_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/qword.h"

class FRenderResource {
public:
    virtual QWORD GetCacheId() = 0;
    virtual INT GetRevision() = 0;
};

#endif
