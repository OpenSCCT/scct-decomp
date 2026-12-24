// area.cpp -- a timeline of children
#include "areas.h"
#include "children.h"
#include "contents.h"
#include <algorithm>

namespace magma {

// Area::SetFramesPerSecond
void Area::SetFramesPerSecond(int rate)
{
    millisecondsPerFrame = 1000 / rate;
}

// Area::GetBounds gives the rectangle around all children.
Region &Area::GetBounds(Region &bounds) const
{
    bounds.left = bounds.right = bounds.top = bounds.bottom = 0;
    for (ChildVector::const_iterator it = children.begin(); it != children.end(); ++it) {
        Region childBounds;
        (*it)->content->GetBounds(childBounds);
        bounds.left = bounds.left < childBounds.left ? bounds.left : childBounds.left;
        bounds.right = bounds.right > childBounds.right ? bounds.right : childBounds.right;
        bounds.top = bounds.top < childBounds.top ? bounds.top : childBounds.top;
        bounds.bottom = bounds.bottom > childBounds.bottom ? bounds.bottom : childBounds.bottom;
    }
    return bounds;
}

// Area::FindChild gives 0 without a child of that number.
Child *Area::FindChild(Id childId) const
{
    for (ChildVector::const_iterator it = children.begin(); it != children.end(); ++it) {
        if ((*it)->id == childId)
            return *it;
    }
    return 0;
}

// Area::GetType
int Area::GetType() const
{
    return AREA_Area;
}

// Area::Accept
void Area::Accept(Visitor &visitor)
{
    visitor.VisitArea(*this);
}

// Area::SetVisible
void Area::SetVisible(bool value, bool includeChildren)
{
    visible = value;
    if (includeChildren) {
        for (ChildVector::iterator it = children.begin(); it != children.end(); ++it)
            (*it)->visible = value;
    }
}

// Area::Draw
void Area::Draw()
{
    if (visible) {
        for (ChildVector::iterator it = children.begin(); it != children.end(); ++it)
            (*it)->Draw();
    }
}

// Area::SetPlaying
void Area::SetPlaying(bool value)
{
    if (playing != value) {
        playing = value;
        for (ChildVector::iterator it = children.begin(); it != children.end(); ++it)
            (*it)->content->SetPlaying(value);
    }
}

// Area::SetTime
void Area::SetTime(int milliseconds, bool update)
{
    time = milliseconds;
    for (ChildVector::iterator it = children.begin(); it != children.end(); ++it)
        (*it)->SetTime(milliseconds, millisecondsPerFrame, update);
}

// Area::Tick
void Area::Tick(int elapsed)
{
    if (playing)
        time += elapsed;
    for (ChildVector::iterator it = children.begin(); it != children.end(); ++it)
        (*it)->Tick(time, elapsed, millisecondsPerFrame, true);
}

// Area::FindChildIndex gives -1 for a child of another area.
int Area::FindChildIndex(Child *child) const
{
    for (unsigned int i = 0; i < children.size(); ++i) {
        if (children[i] == child)
            return i;
    }
    return -1;
}

// Area::~Area
Area::~Area()
{
    for (ChildVector::iterator it = children.begin(); it != children.end(); ++it)
        delete *it;
    children.clear();
}

// Area::RemoveChild
Child *Area::RemoveChild(Child *child)
{
    ChildVector::iterator it = std::find(children.begin(), children.end(), child);
    if (it != children.end()) {
        children.erase(it);
        return child;
    }
    return 0;
}

// Area::Area starts playing and visible, with ten frames a second.
Area::Area()
    : id(0), millisecondsPerFrame(100), playing(true), visible(true)
{
    SetTime(0, true);
}

// Area::ReserveChildren
void Area::ReserveChildren(int count)
{
    if (count > 0)
        children.reserve(count);
}

// Area::InsertChild
void Area::InsertChild(Child *child, int index)
{
    children.insert(children.begin() + index, 1, child);
}

// Area::AddChild
void Area::AddChild(Child *child)
{
    children.push_back(child);
}

} // namespace magma
