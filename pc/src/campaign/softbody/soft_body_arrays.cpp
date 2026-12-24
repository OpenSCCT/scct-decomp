// soft_body_arrays.cpp -- how the arrays of a soft body are stored
#include "soft_body.h"

template FArchive &operator<<(FArchive &Ar, TArray<FESBParticle> &Array);
template FArchive &operator<<(FArchive &Ar, TArray<FBox> &Array);
