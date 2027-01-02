// import_limited_ball_and_socket.h -- a ball and socket joint with limits in a Havok 1 .hke file
//
// The names in this file are invented; the file calls the object "LimitedPointToPoint".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_LIMITED_BALL_AND_SOCKET_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_LIMITED_BALL_AND_SOCKET_H

#include "../constraints/ball_and_socket_constraint.h"
#include "../constraints/generic_constraint.h"
#include "import_constraints.h"

class hkImportLimitedBallAndSocket : public hkImportConstraint {
public:
    hkImportLimitedBallAndSocket(hkImportConstraintSolver* solver);
    virtual ~hkImportLimitedBallAndSocket();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);
    virtual hkConstraint* getConstraint() const;

    static int s_count; // 0x111cf510

    hkImportRigidBody* m_bodyA;
    hkImportRigidBody* m_bodyB;
    hkBallAndSocketConstraint* unk_f4;
    hkGenericConstraint* m_constraint;
    // The numbers of the parts of the constraint, for those who change them later.
    int m_pivotA;
    int m_pivotB;
    int m_basisA;
    int m_basisB;
    int m_limits[3];
};

typedef hkConstraintImporterOf<hkImportLimitedBallAndSocket> hkLimitedBallAndSocketImporter;

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_LIMITED_BALL_AND_SOCKET_H
