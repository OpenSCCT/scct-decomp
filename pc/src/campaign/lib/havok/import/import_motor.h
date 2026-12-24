// import_motor.h -- a motor in a Havok 1 .hke file
//
// The names in this file are invented; the reader calls the object "Motor".
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_MOTOR_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_MOTOR_H

#include "../actions/motor_action.h"
#include "import_actions.h"

class hkImportRigidBody;

class hkImportMotor : public hkImportAction {
public:
    hkImportMotor(hkImportSubspace* subspace);
    virtual ~hkImportMotor();
    virtual const char* getTypeName() const;
    virtual int getCount() const;
    virtual void read(hkImportStream& stream, hkImportLog& log);
    virtual hkAction* getAction() const;

    static int s_count; // 0x111cf4f8

    hkMotorAction* m_action;
    hkImportRigidBody* m_body;
};

typedef hkActionImporterOf<hkImportMotor> hkMotorImporter;

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_MOTOR_H
