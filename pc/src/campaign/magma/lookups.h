// lookups.h -- the library's name tables, and what the types of contents have in common
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_LOOKUPS_H
#define CAMPAIGN_MAGMA_LOOKUPS_H

#include "children.h"
#include "contents.h"

namespace magma {

// The name of a value in one of the library's name tables, and the value of a name, -1 without one.
const char *GetName(int table, int value);
int FindName(int table, const char *name);

// The checksum that stands for a name.
Id HashName(const char *name);

// By the type of a child's content: whether it is drawn by itself.
bool IsShape(const Child *child);

// Whether a type of content has only a position, or a rectangle of its own.
bool HasPositionKeyframe(int type);
bool HasRectKeyframe(int type);

} // namespace magma

#endif // CAMPAIGN_MAGMA_LOOKUPS_H
