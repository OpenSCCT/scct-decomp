// guid_difference.cpp -- the comparison of two identifiers as a function of its own
#include "guid.h"

typedef UBOOL (*GuidComparison)(const FGuid &X, const FGuid &Y);

// operator!= of FGuid (0x3d6bd0). Retail has it out of line; taking its address gives that here.
extern const GuidComparison GuidsDiffer = operator!=;
