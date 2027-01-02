// display_body_transforms.h -- where the pictures of rigid bodies lie on the bodies
//
// The class name and the members "transformArray" and "bodyArray" are those of the library's class table. Others are
// invented.
#ifndef CAMPAIGN_LIB_HAVOK_DISPLAY_BODY_TRANSFORMS_H
#define CAMPAIGN_LIB_HAVOK_DISPLAY_BODY_TRANSFORMS_H

#include "hk_array.h"
#include "hk_math.h"
#include "hk_serializable.h"
#include "rigid_body.h"

class hkSerializedDisplayRbTransforms : public hkSerializable {
public:
    struct Cinfo {
        HK_ALLOCATION()

        Cinfo(); // 0x578c50

        hkArray<hkTransform> m_transformArray;
        hkArray<hkRigidBody*> m_bodyArray;
    };
    struct BodyTransform {
        hkRigidBody* m_body;
        hkTransform m_transform;
    };

    HK_COUNTED_ALLOCATION(HK_USE_DISPLAY)

    hkSerializedDisplayRbTransforms(const Cinfo& cinfo) { updateFromCinfo(cinfo); }
    virtual ~hkSerializedDisplayRbTransforms();
    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const;         // 0x57b4a0
    void updateFromCinfo(const Cinfo& cinfo); // 0x57b810

    hkArray<BodyTransform> m_transforms;
};

#endif // CAMPAIGN_LIB_HAVOK_DISPLAY_BODY_TRANSFORMS_H
