// import_spring.h -- a spring in a Havok 1 .hke file
//
// The names in this file are invented; the reader calls the object "Spring".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_SPRING_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_SPRING_H

#include "../actions/spring_action.h"
#include "import_actions.h"

class hkImportRigidBody;

class hkImportSpring : public hkImportAction {
public:
    hkImportSpring(hkImportSubspace* subspace);
    virtual ~hkImportSpring();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);
    virtual hkAction* getAction() const;

    static int s_count; // 0x111cf4ec

    hkSpringAction* m_action;
    hkImportRigidBody* m_bodyA;
    hkImportRigidBody* m_bodyB;
};

typedef hkActionImporterOf<hkImportSpring> hkSpringImporter;

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_SPRING_H
