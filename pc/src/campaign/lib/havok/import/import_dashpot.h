// import_dashpot.h -- a dashpot in a Havok 1 .hke file
//
// The names in this file are invented; the reader calls the object "Dashpot".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_DASHPOT_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_DASHPOT_H

#include "../actions/dashpot_action.h"
#include "import_actions.h"

class hkImportRigidBody;

class hkImportDashpot : public hkImportAction {
public:
    hkImportDashpot(hkImportSubspace* subspace);
    virtual ~hkImportDashpot();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);
    virtual hkAction* getAction() const;

    static int s_count; // 0x111cf4f0

    hkDashpotAction* m_action;
    hkImportRigidBody* m_bodyA;
    hkImportRigidBody* m_bodyB;
};

typedef hkActionImporterOf<hkImportDashpot> hkDashpotImporter;

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_DASHPOT_H
