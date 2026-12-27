// line_batcher_destroy.h -- FLineBatcher's destructor, for the functions that have it in line
#ifndef VERSUS_RENDER_LINE_BATCHER_DESTROY_H
#define VERSUS_RENDER_LINE_BATCHER_DESTROY_H

#include "line_batcher.h"

inline FLineBatcher::~FLineBatcher()
{
    Flush();
}

#endif
