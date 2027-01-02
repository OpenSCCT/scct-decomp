// null_collision_filter.cpp -- how hkNullCollisionFilter, which lets everything collide, is made
//
// The names in this file are invented.
#include "collision_filters.h"

// VIEW: part of hkNullCollisionFilter, to be joined with collision_filters.h
class hkNullCollisionFilterFromCinfo : public hkNullCollisionFilter {
public:
    hkNullCollisionFilterFromCinfo(const hkCollisionFilter::Cinfo& cinfo);
};

// Makes the filter from a description, which says nothing. An invented name.
hkNullCollisionFilterFromCinfo::hkNullCollisionFilterFromCinfo(const hkCollisionFilter::Cinfo& cinfo)
{
}

// Makes the filter for the reader of files. An invented name.
hkSerializable* hkCreateNullCollisionFilter()
{
    return new hkNullCollisionFilter;
}
