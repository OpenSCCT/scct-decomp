// import_angular_dashpot.h -- an angular dashpot in a Havok 1 .hke file
//
// The names in this file are invented; the reader calls the object "AngularDashpot".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_ANGULAR_DASHPOT_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_ANGULAR_DASHPOT_H

#include "../actions/angular_dashpot_action.h"
#include "import_actions.h"

class hkImportRigidBody;

class hkImportAngularDashpot : public hkImportAction {
public:
    hkImportAngularDashpot(hkImportSubspace* subspace);
    virtual ~hkImportAngularDashpot();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);
    virtual hkAction* getAction() const;

    static int s_count; // 0x111cf4f4

    hkAngularDashpotAction* m_action;
    hkImportRigidBody* m_bodyA;
    hkImportRigidBody* m_bodyB;
};

typedef hkActionImporterOf<hkImportAngularDashpot> hkAngularDashpotImporter;

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_ANGULAR_DASHPOT_H
