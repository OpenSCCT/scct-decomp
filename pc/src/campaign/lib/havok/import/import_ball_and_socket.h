// import_ball_and_socket.h -- a ball and socket joint in a Havok 1 .hke file
//
// The names in this file are invented; the file calls the object "PointToPoint".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_BALL_AND_SOCKET_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_BALL_AND_SOCKET_H

#include "../constraints/ball_and_socket_constraint.h"
#include "import_constraints.h"

class hkImportBallAndSocket : public hkImportConstraint {
public:
    hkImportBallAndSocket(hkImportConstraintSolver* solver);
    virtual ~hkImportBallAndSocket();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);
    virtual hkConstraint* getConstraint() const;

    static int s_count; // 0x111cf500

    hkImportRigidBody* m_bodyA;
    hkImportRigidBody* m_bodyB;
    hkBallAndSocketConstraint* m_constraint;
};

typedef hkConstraintImporterOf<hkImportBallAndSocket> hkBallAndSocketImporter;

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_BALL_AND_SOCKET_H
