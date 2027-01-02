// contact_point_functions.cpp -- functions of contact points that the image has on their own beside their copies in the agents
//
// The names are invented.
#include "collision.h"

// VIEW: part of hkContactPoint, to be joined with collision.h.
class hkContactPointSetters : public hkContactPoint {
public:
    void setNormal(const hkVector4& normal) { m_normal = normal; }
    void set(const hkVector4& position, const hkVector4& normal, hkReal distance)
    {
        m_position = position;
        m_normal = normal;
        m_position.w = distance;
    }
};

// A triangle that a welder agent has met, with the contact that it gives.
struct hkWelderContact {
    hkVector4 unk_00[5];
    hkContactPointSetters m_contact;
    int m_kind;
    int m_firstKey;
    int m_secondKey;
    bool m_isEdge;
    bool m_isUsed;
};

// The contacts that a welder agent is working on. All functions set something in the last one.
class hkWelderContacts : public hkArray<hkWelderContact> {
public:
    void setContact(const hkVector4& position, const hkVector4& normal, hkReal distance);
    void setKind(int kind);
    void setKeys(int firstKey, int secondKey);
    void setIsEdge(bool isEdge);
    void setIsUsed(bool isUsed);

    hkWelderContact& getLast() { return m_data[m_size - 1]; }
};

// The point, the normal and the distance of the last contact.
void hkWelderContacts::setContact(const hkVector4& position, const hkVector4& normal, hkReal distance)
{
    getLast().m_contact.set(position, normal, distance);
}

// What kind of contact it is.
void hkWelderContacts::setKind(int kind)
{
    getLast().m_kind = kind;
}

// The numbers of the two shapes.
void hkWelderContacts::setKeys(int firstKey, int secondKey)
{
    getLast().m_firstKey = firstKey;
    getLast().m_secondKey = secondKey;
}

// The first flag.
void hkWelderContacts::setIsEdge(bool isEdge)
{
    getLast().m_isEdge = isEdge;
}

// The second flag.
void hkWelderContacts::setIsUsed(bool isUsed)
{
    getLast().m_isUsed = isUsed;
}

#pragma inline_depth(0)
// Makes the compiler give out the inline functions. This function is not part of the image.
void hkKeepContactPointSetters(hkContactPointSetters& contact, const hkVector4& position, const hkVector4& normal)
{
    contact.setNormal(normal);
    contact.set(position, normal, 0.0f);
}
#pragma inline_depth()
