// placeholder.cpp -- a content with a place and a size that draws nothing
#include "contents.h"

namespace magma {

// Placeholder::Placeholder
Placeholder::Placeholder()
    : Content(&key)
{
}

// Placeholder::Accept
void Placeholder::Accept(Visitor &visitor)
{
    visitor.VisitPlaceholder(*this);
}

// Placeholder::GetType
int Placeholder::GetType() const
{
    return CONTENT_Placeholder;
}

// Placeholder::Draw
void Placeholder::Draw()
{
}

} // namespace magma
