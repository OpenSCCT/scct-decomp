// canvas_util_destroy.h -- FCanvasUtil's destructor (0x111c00), for the functions that have it in line
#ifndef VERSUS_CANVAS_CANVAS_UTIL_DESTROY_H
#define VERSUS_CANVAS_CANVAS_UTIL_DESTROY_H

#include "canvas_util.h"

inline FCanvasUtil::~FCanvasUtil()
{
    Flush();
}

#endif
