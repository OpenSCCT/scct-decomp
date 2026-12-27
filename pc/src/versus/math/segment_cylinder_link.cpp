// segment_cylinder_link.cpp -- a segment against a capsule, linked in as context
//
// Never a unit of its own. The recorded unit brings an approximate SafeNormal for its own link.
// It is renamed here so that the recorded SafeNormal can be linked beside it.
#define SafeNormal SafeNormalForCylinder
#include "segment_capsule_check.cpp"
