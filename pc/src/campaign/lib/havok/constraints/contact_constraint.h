// contact_constraint.h -- the constraint that keeps two bodies apart at their contact points
//
// The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_CONTACT_CONSTRAINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_CONTACT_CONSTRAINT_H

#include "../collision.h"
#include "../hk_inline_array.h"
#include "constraint.h"

// What the solver knows of a contact point from step to step.
class hkContactPointProperties {
public:
    hkContactPointProperties()
    {
        m_impulse = 0.0f;
        m_bounceVelocity = 0.0f;
    }

    hkReal getRestitution() const { return m_restitution; }

    hkReal m_impulse;
    // How fast the point has to part again.
    hkReal m_bounceVelocity;
    hkReal m_friction;
    hkReal m_restitution;
    int unk_10;
    hkReal unk_14;
    short unk_18;
};

// The array of them.
class hkContactPropertiesArray : public hkInlineArray<hkContactPointProperties, 4> {
public:
    void setSizeUnchecked(int numElements) { m_size = numElements; }
};

// What the solver knows of the friction between the two bodies.
struct hkContactFriction {
    enum { POINT_REMOVED = 5, POINT_ADDED = 6 };

    hkContactFriction();

    int m_flags;
    hkReal unk_04[7];
    // Two directions along the surface.
    hkVector4 m_tangent;
    hkVector4 m_bitangent;
};

// Gives every contact point a number that it keeps while others go.
class hkContactIds : public hkInlineArray<unsigned char, 8> {
public:
    enum { UNUSED = 0xff };

    int add(unsigned char index);     // 0x56e100
    void release(int id);             // 0x56de10
    unsigned char* getData() { return m_data; }
    // Frees a number and returns the place it stood for.
    __forceinline int remove(int id)
    {
        unsigned char& entry = m_data[id];
        int index = entry;
        entry = UNUSED;
        return index;
    }
    void indexRemoved(int index);     // 0x56de20
    void getAll(hkArray<unsigned short>& ids) const; // 0x567bc0
};

// Writes the rows of all contact points and of the friction between the bodies.
void hkBuildContactRows(const hkContactPoint* points, int numPoints, hkContactPointProperties* properties,
                        hkContactFriction* friction, const hkConstraintInput& input,
                        hkConstraintOutput& output); // 0x715840

class hkContactConstraint : public hkConstraint {
public:
    enum { MAX_POINTS = 250 };

    hkContactConstraint(); // 0x56e3b0
    virtual ~hkContactConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    // Returns the number of the new point.
    int addPoint(hkContactPoint*& point, hkContactPointProperties*& properties); // 0x56e210
    void removePoint(unsigned short id);                                       // 0x56de50
    int getNumPoints() const { return m_properties.getSize(); }
    hkContactPoint& getPoint(unsigned short id) { return m_points[m_ids[id]]; }                    // 0x567770
    hkContactPointProperties& getProperties(unsigned short id) { return m_properties[m_ids[id]]; } // 0x567790

    int unk_1c;
    hkContactIds m_ids;
    hkArray<hkContactPoint> m_points;
    int unk_40;
    hkContactFriction m_friction;
    hkContactPropertiesArray m_properties;
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_CONTACT_CONSTRAINT_H
