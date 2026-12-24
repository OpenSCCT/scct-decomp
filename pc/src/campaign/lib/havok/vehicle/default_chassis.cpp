// default_chassis.cpp -- hkDefaultChassis: the chassis without additions
#include "chassis_component.h"

// hkDefaultChassis::getCinfo: the chassis adds nothing to the base class. The name comes from the
// class description.
void hkDefaultChassis::getCinfo(Cinfo& cinfo) const
{
    hkChassisComponent::getCinfo(cinfo);
}

// hkDefaultChassis::updateFromCinfo: the chassis adds nothing to the base class. The name comes
// from the class description.
void hkDefaultChassis::updateFromCinfo(const Cinfo& cinfo)
{
    hkChassisComponent::updateFromCinfo(cinfo);
}

// hkDefaultChassis::hkDefaultChassis: makes the chassis a construction record describes.
hkDefaultChassis::hkDefaultChassis(const Cinfo& cinfo) : hkChassisComponent(cinfo)
{
}
