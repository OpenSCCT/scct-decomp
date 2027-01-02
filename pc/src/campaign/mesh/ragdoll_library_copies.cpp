// ragdoll_library_copies.cpp -- the functions of the physics library that the code of the ragdoll keeps a copy of
#include "ragdoll_views.h"

// hkVector4::setRotated, 0xd7570
extern void (hkVector4::*const SetRotated)(const hkQuaternion&, const hkVector4&) = &hkVector4::setRotated;

// hkRagdollConstraint::Cinfo::setInBodySpace, 0xcb340
extern void (hkRagdollConstraint::Cinfo::*const SetInBodySpace)(hkRigidBody*, hkRigidBody*, const hkVector4&,
    const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&, const hkVector4&)
    = &hkRagdollConstraint::Cinfo::setInBodySpace;

// GetHavokTransform, 0xcc780
extern void (*const ToHavok)(const FVector &, const FRotator &, FLOAT, hkTransform &) = GetHavokTransform;
