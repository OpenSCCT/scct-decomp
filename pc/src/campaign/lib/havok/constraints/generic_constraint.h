// generic_constraint.h -- a constraint that is put together from a list of commands
//
// The class name and the members of the construction record are names in the library's class table
// (0x1132b718). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_GENERIC_CONSTRAINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_GENERIC_CONSTRAINT_H

#include "../rigid_body.h"
#include "constraint.h"
#include "constraint_rows.h"
#include "motor_controller.h"

// Changes the commands while they run, or gives a value to them.
class hkConstraintModifier {
public:
    virtual void modify(void* state, int index) = 0;
    virtual hkReal getValue(void* state, int index) = 0;
};

// The construction record of the constraint.
struct hkGenericConstraintCinfo : public hkConstraint::Cinfo {
    HK_ALLOCATION()

    hkGenericConstraintCinfo(); // 0x71eb50

    int m_infoMaxSizeOfJacobians;
    int m_infoSizeOfJacobians;
    int m_infoSizeOfSchemas;
    int m_infoNumSolverResults;
    hkArray<hkVector4> m_schemeData;
    hkArray<int> m_schemeCommands;
    hkArray<hkConstraintModifier*> m_schemeModifiers;
    hkArray<hkMotorController*> m_schemeMotors;
    int m_schemeResultsSize;
};

// The commands and their numbers.
struct hkGenericConstraintScheme {
    enum { SIZE_OF_FIRST_SCHEMA = 0x18 };

    enum Command {
        COMMAND_END = 0,
        COMMAND_SET_PIVOT_A = 1,
        COMMAND_SET_PIVOT_B = 2,
        COMMAND_SET_LINEAR_AXIS_A = 3,
        COMMAND_SET_LINEAR_AXIS_B = 4,
        COMMAND_SET_LINEAR_AXIS = 5,
        COMMAND_CONSTRAIN_LINEAR = 6,
        COMMAND_CONSTRAIN_ALL_LINEAR = 7,
        COMMAND_SET_ANGULAR_BASIS_A = 8,
        COMMAND_SET_ANGULAR_BASIS_B = 9,
        COMMAND_SET_IDENTITY_BASIS_A = 10,
        COMMAND_SET_IDENTITY_BASIS_B = 11,
        COMMAND_CONSTRAIN_TO_ANGULAR = 12,
        COMMAND_CONSTRAIN_ALL_ANGULAR = 13,
        COMMAND_ANGULAR_MOTOR = 14,
        COMMAND_LINEAR_MOTOR = 15,
        COMMAND_LINEAR_LIMIT = 16,
        COMMAND_ANGULAR_LIMIT = 17,
        COMMAND_CONE_LIMIT = 18,
        COMMAND_TWIST_LIMIT = 19,
        COMMAND_ANGULAR_FRICTION = 20,
        COMMAND_LINEAR_FRICTION = 21,
        COMMAND_BEGIN_LIMIT = 22,
        COMMAND_END_LIMIT = 23,
        COMMAND_MODIFY = 24,
        COMMAND_GET_VALUE = 25
    };

    void getCinfo(hkGenericConstraintCinfo& cinfo) const;          // 0x71e510
    void updateFromCinfo(const hkGenericConstraintCinfo& cinfo); // 0x71e7d0
    // Nothing but the end of the commands.
    void initInfo()
    {
        m_info.clear();
        m_info.add(SIZE_OF_FIRST_SCHEMA, 0, 0);
    }
    hkConstraintInfo m_info;
    hkArray<hkVector4> m_data;
    hkArray<int> m_commands;
    hkArray<hkConstraintModifier*> m_modifiers;
    hkArray<hkMotorController*> m_motors;
    hkArray<hkConstraintResult> m_results;
};

// What the commands have set so far, all of it in world space.
struct hkGenericConstraintState {
    const hkVector4& getAxisA(int axis) const { return (&m_basisA.m_column0)[axis]; }
    const hkVector4& getAxisB(int axis) const { return (&m_basisB.m_column0)[axis]; }

    hkVector4 m_pivotA;
    hkVector4 m_pivotB;
    hkVector4 m_linearAxes[3];
    hkRotation m_basisA;
    hkRotation m_basisB;
    hkEntity* m_bodyA;
    hkEntity* m_bodyB;
    int m_resultIndex;
};

class hkGenericConstraint : public hkRigidConstraint {
public:
    typedef hkGenericConstraintCinfo Cinfo;

    hkGenericConstraint(hkEntity* bodyA, hkEntity* bodyB); // 0x71bf00
    hkGenericConstraint(const Cinfo& cinfo);               // 0x71c030
    virtual ~hkGenericConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults();
    virtual int getNumResults() const;
    virtual hkBool needsCallback() const;
    virtual int getType() const;
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    hkGenericConstraintScheme* getScheme();
    // Replaces some of the stored numbers.
    void setData(int first, int count, const hkVector4* data); // 0x71a840
    // Obeys the commands (0x71b800).
    void runScheme(
        hkGenericConstraintScheme& scheme, const hkConstraintInput& input,
            hkConstraintOutput& output);

    // One command each. They take the numbers that follow the command from both lists.
    void constrainAllLinear(int*& command, hkVector4*& data, hkGenericConstraintScheme& scheme,
        hkGenericConstraintState& state, const hkConstraintInput& input,
            hkConstraintOutput& output);
    void constrainLinear(int*& command, hkVector4*& data, hkGenericConstraintScheme& scheme,
        hkGenericConstraintState& state, const hkConstraintInput& input,
            hkConstraintOutput& output);
    void constrainToAngular(int*& command, hkVector4*& data, hkGenericConstraintScheme& scheme,
        hkGenericConstraintState& state, const hkConstraintInput& input,
            hkConstraintOutput& output);
    void constrainAllAngular(int*& command, hkVector4*& data, hkGenericConstraintScheme& scheme,
        hkGenericConstraintState& state, const hkConstraintInput& input,
            hkConstraintOutput& output);
    void limitTwist(int*& command, hkVector4*& data, hkGenericConstraintScheme& scheme,
        hkGenericConstraintState& state, const hkConstraintInput& input,
            hkConstraintOutput& output);
    void rubAngular(int*& command, hkVector4*& data, hkGenericConstraintScheme& scheme,
        hkGenericConstraintState& state, const hkConstraintInput& input,
            hkConstraintOutput& output);
    void rubLinear(int*& command, hkVector4*& data, hkGenericConstraintScheme& scheme,
        hkGenericConstraintState& state, const hkConstraintInput& input,
            hkConstraintOutput& output);
    void limitLinear(int*& command, hkVector4*& data, hkGenericConstraintScheme& scheme,
        hkGenericConstraintState& state, const hkConstraintInput& input,
            hkConstraintOutput& output);
    void limitAngular(int*& command, hkVector4*& data, hkGenericConstraintScheme& scheme,
        hkGenericConstraintState& state, const hkConstraintInput& input,
            hkConstraintOutput& output);
    void limitCone(int*& command, hkVector4*& data, hkGenericConstraintScheme& scheme,
        hkGenericConstraintState& state, const hkConstraintInput& input,
            hkConstraintOutput& output);
    void driveAngular(int*& command, hkVector4*& data, hkGenericConstraintScheme& scheme,
        hkGenericConstraintState& state, const hkConstraintInput& input,
            hkConstraintOutput& output);
    void driveLinear(int*& command, hkVector4*& data, hkGenericConstraintScheme& scheme,
        hkGenericConstraintState& state, const hkConstraintInput& input,
            hkConstraintOutput& output);

    hkGenericConstraintScheme m_scheme;
};

// Writes the commands of a constraint.
class hkGenericConstraintBuilder {
public:
    // The others follow it. Those which store numbers return the place of the first.
    void begin(hkGenericConstraint* constraint);
    int setLinearAxisA(const hkVector4& axis, int index);
    int setLinearAxisB(const hkVector4& axis, int index);
    int setLinearAxis(const hkVector4& axis, int index);
    void constrainLinear(int index);
    int setAngularBasisA(const hkRotation& basis);
    int setAngularBasisB(const hkRotation& basis);
    void setIdentityBasisA();
    void setIdentityBasisB();
    int setPivotA(const hkVector4& pivot);
    int setPivotB(const hkVector4& pivot);
    int setPivotInWorld(const hkVector4& pivot);
    int setLinearLimit(unsigned char axis, hkReal minimum, hkReal maximum);
    int setAngularLimit(unsigned char axis, hkReal minimum, hkReal maximum);
    int setConeLimit(unsigned char axis, hkReal angle);
    int setTwistLimit(unsigned char twistAxis, unsigned char planeAxis, hkReal minimum,
        hkReal maximum);
    int setAngularMotor(unsigned char axis, hkMotorController* motor);
    int setLinearMotor(unsigned char axis, hkMotorController* motor);
    int setAngularFriction(unsigned char axis, hkReal friction);
    int setLinearFriction(unsigned char axis, hkReal friction);
    int beginLimit(hkReal minimum, hkReal maximum);
    void endLimit();
    void modify(hkConstraintModifier* modifier, int index);
    void getValue(hkConstraintModifier* modifier, int index);
    void end();
    void constrainAllLinear();
    void constrainToAngular(int index);
    void constrainAllAngular();

    hkGenericConstraint* m_constraint;
    hkGenericConstraintScheme* m_scheme;
    int m_numOpenLimits;
    int unk_0c;
    hkBool m_hasLinearAxisA[3];
    hkBool m_hasLinearAxisB[3];
    hkBool m_hasBasisA;
    hkBool m_hasBasisB;
    hkBool m_hasPivotA;
    hkBool m_hasPivotB;

private:
    void addCommand(int command) { m_scheme->m_commands.pushBack(command); }
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_GENERIC_CONSTRAINT_H
