// display_body_transforms.cpp -- where the pictures of rigid bodies lie on the bodies
//
// The names of the functions are invented.
#include "cinfo_functions.h"
#include "display_body_transforms.h"

// Constructor.
hkSerializedDisplayRbTransforms::Cinfo::Cinfo()
{
}

// Destructor.
hkSerializedDisplayRbTransforms::~hkSerializedDisplayRbTransforms()
{
    int numTransforms = m_transforms.getSize();
    for (int i = 0; i < numTransforms; i++) {
        m_transforms[i].m_body->removeReference();
    }
}

// Fills a construction record.
void hkSerializedDisplayRbTransforms::getCinfo(Cinfo& cinfo) const
{
    int numTransforms = m_transforms.getSize();
    cinfo.m_transformArray.setSize(numTransforms);
    cinfo.m_bodyArray.setSize(numTransforms);
    for (int i = 0; i < numTransforms; i++) {
        cinfo.m_transformArray[i] = m_transforms[i].m_transform;
        cinfo.m_bodyArray[i] = m_transforms[i].m_body;
    }
}

// Takes the values of a construction record.
void hkSerializedDisplayRbTransforms::updateFromCinfo(const Cinfo& cinfo)
{
    int numOld = m_transforms.getSize();
    int numNew = cinfo.m_bodyArray.getSize();
    int i;
    for (i = 0; i < numNew; i++) {
        cinfo.m_bodyArray[i]->addReference();
    }
    for (i = 0; i < numOld; i++) {
        m_transforms[i].m_body->removeReference();
    }
    m_transforms.setSize(numNew);
    for (i = 0; i < numNew; i++) {
        m_transforms[i].m_transform = cinfo.m_transformArray[i];
        m_transforms[i].m_body = cinfo.m_bodyArray[i];
    }
}

template struct hkCinfoFunctionsOf<hkSerializedDisplayRbTransforms>;
