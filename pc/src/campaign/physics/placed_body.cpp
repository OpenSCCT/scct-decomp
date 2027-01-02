// placed_body.cpp -- whether a body can be put somewhere else
#include "../lib/havok/rigid_body.h"

// VIEW: part of hkPlacedBody, to be joined with havok_bodies.h, where the same function stands in the class
class CPlacedBody : public hkRigidBody {
public:
    hkBool canBePlaced() const;
};

// hkPlacedBody::canBePlaced: a fixed body in a world stays where it is. The name is invented.
hkBool CPlacedBody::canBePlaced() const
{
    return !(m_isFixed && m_world);
}
