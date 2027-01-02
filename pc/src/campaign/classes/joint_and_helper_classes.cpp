// joint_and_helper_classes.cpp -- how the engine makes the class objects of
// EHkLimitedHingeConstraint and HelperMeshActor, and how it constructs actors of these classes
#include "../physics/constraint_actors.h"

#include "../actor/static_mesh_actor.h"

// AEHkConstraint::AEHkConstraint: starts without a constraint.
AEHkConstraint::AEHkConstraint()
{
}

// Engine.EHkLimitedHingeConstraint: 0x328 bytes. The script gives it no members.
class AEHkLimitedHingeConstraint : public AEHkConstraint {
public:
    DECLARE_LAZY_CLASS_IN(AEHkLimitedHingeConstraint, L"Engine")
};

// Constructs a limited hinge over a copy of its defaults (0xa1450). The name is invented.
void ConstructLimitedHingeConstraint(void *Place)
{
    new(Place) AEHkLimitedHingeConstraint;
}
