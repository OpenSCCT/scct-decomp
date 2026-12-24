// import_transform.h -- turns vectors and rotations of a .hke file into the axes of the game
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_TRANSFORM_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_TRANSFORM_H

#include "../hk_math.h"

class hkImportTransform {
public:
    // Which axes change.
    enum Mode { UNCHANGED, MIRROR_X, MIRROR_Y, MIRROR_Z, SWAP_Y_AND_Z };

    hkImportTransform(Mode mode); // 0x71efc0
    void setMode(Mode mode);      // 0x71ee70
    void setMatrix(const hkRotation& matrix); // 0x71ed70

    void transformVector(hkVector4& vector) const;       // 0x71eca0
    void transformRotation(hkQuaternion& rotation) const; // 0x71ecb0
    void transformMatrix(hkRotation& rotation) const;     // 0x71ed20
    void transformPlace(hkTransform& place) const;        // 0x71ed30
    void transformAngle(hkReal& angle) const;             // 0x71ed50
    void transformLimits(hkReal& minimum, hkReal& maximum) const; // 0x71ee30

    hkRotation m_matrix;
    hkBool m_isMirror;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_TRANSFORM_H
