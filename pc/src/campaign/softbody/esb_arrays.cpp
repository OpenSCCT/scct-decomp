// esb_arrays.cpp -- how the arrays of the game's soft bodies are stored
#include "../core/array_archive.h"
#include "../level/primitive.h"
#include "esb_bodies.h"

// The links of a body.
// 0x152a00
template FArchive &operator<<(FArchive &Ar, TArray<FESBLink> &Array);
// The triangles of a custom body.
// 0x373d60
template FArchive &operator<<(FArchive &Ar, TArray<FESBTriangle> &Array);
// The corners of a custom body.
// 0x373e20
template FArchive &operator<<(FArchive &Ar, TArray<FESBCorner> &Array);
// The lists of numbers of a custom body.
// 0x373ee0
template FArchive &operator<<(FArchive &Ar, TArray<TArray<INT> > &Array);
// The edges of a custom body.
// 0x373fb0
template FArchive &operator<<(FArchive &Ar, TArray<FESBEdge> &Array);
