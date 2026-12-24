// autonomous_area_inst.cpp -- the content that shows another area at a time of its own
#include "instances.h"

namespace magma {

// AutonomousAreaInst::AutonomousAreaInst
AutonomousAreaInst::AutonomousAreaInst()
    : time(0), playing(true)
{
}

// AutonomousAreaInst::GetType
int AutonomousAreaInst::GetType() const
{
    return CONTENT_AutonomousAreaInst;
}

// AutonomousAreaInst::Accept
void AutonomousAreaInst::Accept(Visitor &visitor)
{
    visitor.VisitAutonomousAreaInst(*this);
}

// AutonomousAreaInst::Draw
void AutonomousAreaInst::Draw()
{
    if (link.area)
        link.area->SetTime(time, false);
    AreaInst::Draw();
}

// AutonomousAreaInst::GetBounds
Region &AutonomousAreaInst::GetBounds(Region &bounds)
{
    if (link.area)
        link.area->SetTime(time, false);
    return AreaInst::GetBounds(bounds);
}

// AutonomousAreaInst::Tick
void AutonomousAreaInst::Tick(int milliseconds, int elapsed)
{
    if (link.area)
        link.timing->Advance(&time, &playing, link.area, milliseconds, elapsed);
}

} // namespace magma
