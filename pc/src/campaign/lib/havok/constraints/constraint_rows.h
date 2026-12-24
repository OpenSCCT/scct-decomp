// constraint_rows.h -- the rows that a constraint writes for the solver
//
// A constraint describes itself with two lists. The rows (called Jacobians in the class table of the library) say how
// the bodies move against each other, one per direction. The schemas say what the solver does with them: every schema
// starts with a word that holds its kind, its size and the kind of its rows. The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_CONSTRAINT_ROWS_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_CONSTRAINT_ROWS_H

#include "constraint.h"

// What the solver finds out for one row.
struct hkConstraintResult {
    void clear()
    {
        unk_00 = 0.0f;
        m_offset = 0.0f;
    }

    hkReal unk_00;
    hkReal m_offset; // How far the bodies have slipped along the row.
};

// What the solver knows about a body.
struct hkSolverBody {
    const hkVector4& getCenterOfMass() const { return m_centerOfMass; }       // 0x712bf0
    const hkRotation& getWorldToInertia() const { return m_worldToInertia; } // 0x712c00

    unsigned char unk_00[0xc];
    // The inertia is the same about every axis, so directions need no turn.
    hkBool m_isInertiaRound;
    hkVector4 unk_10;
    hkVector4 unk_20;
    hkVector4 m_inverseInertia; // w is the inverse of the mass.
    hkVector4 m_centerOfMass;
    hkRotation m_worldToInertia;
};

struct hkConstraintInput {
    const hkSolverBody* m_bodyA;
    const hkSolverBody* m_bodyB;
    hkReal m_timeStep;           // Forces become impulses with it.
    hkReal m_positionFactor;     // Position errors become velocities with it.
    hkReal unk_10;
    hkReal m_velocityFactor;
};

// Added to a sum before it is divided by.
#define HK_ROW_EPSILON 1.1920929e-7f

// A direction in which two points move against each other.
class hkLinearRow {
public:
    void setRightHandSide(hkReal value) { m_linear(3) = value; }           // 0x712c60
    void setInverseVirtualMass(hkReal value) { m_angularA(3) = value; }    // 0x712c80
    void setVirtualMass(hkReal value) { m_angularB(3) = value; }           // 0x712c90
    __forceinline hkReal getDiagonal(const hkSolverBody& bodyA, const hkSolverBody& bodyB) const // 0x712ca0
    {
        hkVector4 squareA;
        squareA.setMul4(m_angularA, m_angularA);
        hkVector4 squareB;
        squareB.setMul4(m_angularB, m_angularB);
        squareA.mul4(bodyA.m_inverseInertia);
        squareB.mul4(bodyB.m_inverseInertia);
        hkVector4 sum;
        sum.setAdd(squareA, squareB);
        hkReal angular = sum.sum3();
        hkReal inverseMass = bodyA.m_inverseInertia(3) + bodyB.m_inverseInertia(3) + HK_ROW_EPSILON;
        return angular + inverseMass;
    }
    // How much a push along another row moves this one.
    __forceinline hkReal getNonDiagonal(const hkSolverBody& bodyA, const hkSolverBody& bodyB, const hkLinearRow& other) const // 0x712df0
    {
        hkVector4 linear;
        linear.setMul4(other.m_linear, m_linear);
        hkVector4 productA;
        productA.setMul4(m_angularA, other.m_angularA);
        hkVector4 productB;
        productB.setMul4(m_angularB, other.m_angularB);
        hkVector4 linearA;
        linearA.setMul(bodyA.m_inverseInertia(3), linear);
        hkVector4 linearB;
        linearB.setMul(bodyB.m_inverseInertia(3), linear);
        productA.mul4(bodyA.m_inverseInertia);
        productB.mul4(bodyB.m_inverseInertia);
        linearA.add(linearB);
        productA.add(productB);
        productA.add(linearA);
        return productA.sum3();
    }

    hkVector4 m_linear;   // w is the velocity that the solver aims at.
    hkVector4 m_angularA; // w is 1 / the next one.
    hkVector4 m_angularB; // w is the velocity that a push of 1 makes.
};

// An axis about which two bodies turn against each other.
class hkAngularRow {
public:
    void setInverseVirtualMass(hkReal value) { m_angularA(3) = value; } // 0x712c70
    void setRightHandSide(hkReal value) { m_angularB(3) = value; }
    __forceinline hkReal getDiagonal(const hkSolverBody& bodyA, const hkSolverBody& bodyB) const // 0x712d50
    {
        hkVector4 squareA;
        squareA.setMul4(m_angularA, m_angularA);
        hkVector4 squareB;
        squareB.setMul4(m_angularB, m_angularB);
        squareA.mul4(bodyA.m_inverseInertia);
        squareB.mul4(bodyB.m_inverseInertia);
        squareA.add(squareB);
        return squareA.sum3() + HK_ROW_EPSILON;
    }

    hkVector4 m_angularA; // w is 1 / the velocity that a push of 1 makes.
    hkVector4 m_angularB; // w is the velocity that the solver aims at.
};

// The word that every schema starts with.
class hkConstraintSchema {
public:
    enum Rows { ROWS_BEGIN = 1, ROWS_NONE = 2, ROWS_LINEAR = 3, ROWS_ANGULAR = 4 };

    void setHeader(int kind, int size, int rows) // 0x712c10
    {
        m_kindSizeAndRows = ((rows << 8 | size) << 8) | kind;
    }

    int m_kindSizeAndRows;
};

// The start of a constraint.
class hkBeginSchema : public hkConstraintSchema {
public:
    void set(const hkSolverBody* bodyA, const hkSolverBody* bodyB, void* rows, hkConstraintResult* results,
        int sizeOfResults) // 0x712c30
    {
        setHeader(1, sizeof(hkBeginSchema), ROWS_BEGIN);
        m_bodyA = bodyA;
        m_bodyB = bodyB;
        m_results = results;
        m_sizeOfResults = sizeOfResults;
        m_rows = rows;
    }

    void* m_rows;
    hkConstraintResult* m_results;
    const hkSolverBody* m_bodyA;
    const hkSolverBody* m_bodyB;
    int m_sizeOfResults;
};

// Keeps two points together in one direction.
class hkLinearSchema : public hkConstraintSchema {
public:
    void set() { setHeader(0xd, sizeof(hkLinearSchema), ROWS_LINEAR); } // 0x713090
};

// Keeps two bodies from turning about one axis.
class hkAngularSchema : public hkConstraintSchema {
public:
    void set() { setHeader(0xc, sizeof(hkAngularSchema), ROWS_ANGULAR); } // 0x7130a0
};

class hkLinearFrictionSchema : public hkConstraintSchema {
public:
    void set(hkReal maxImpulse) // 0x7130b0
    {
        setHeader(6, sizeof(hkLinearFrictionSchema), ROWS_LINEAR);
        m_maxImpulse = maxImpulse;
    }

    hkReal m_maxImpulse;
};

class hkLinearMotorSchema : public hkConstraintSchema {
public:
    // The first two are not used.
    void set(hkReal, hkReal, const hkReal* impulses, hkConstraintResult* result) // 0x7130c0
    {
        setHeader(5, sizeof(hkLinearMotorSchema), ROWS_LINEAR);
        m_minImpulse = impulses[0];
        m_maxImpulse = impulses[1];
        m_result = result;
    }

    hkReal m_minImpulse;
    hkReal m_maxImpulse;
    hkConstraintResult* m_result;
};

class hkAngularMotorSchema : public hkConstraintSchema {
public:
    // The first two are not used.
    void set(hkReal, hkReal, const hkReal* impulses, hkConstraintResult* result) // 0x7130e0
    {
        setHeader(4, sizeof(hkAngularMotorSchema), ROWS_ANGULAR);
        m_minImpulse = impulses[0];
        m_maxImpulse = impulses[1];
        m_result = result;
    }

    hkReal m_minImpulse;
    hkReal m_maxImpulse;
    hkConstraintResult* m_result;
};

class hkAngularFrictionSchema : public hkConstraintSchema {
public:
    void set(hkReal maxImpulse) // 0x713100
    {
        setHeader(9, sizeof(hkAngularFrictionSchema), ROWS_ANGULAR);
        m_maxImpulse = maxImpulse;
    }

    hkReal m_maxImpulse;
};

class hkAngularLimitSchema : public hkConstraintSchema {
public:
    void set(hkReal minimum, hkReal maximum, hkReal tau) // 0x713110
    {
        setHeader(0xa, sizeof(hkAngularLimitSchema), ROWS_ANGULAR);
        m_minimum = minimum;
        m_maximum = maximum;
        m_tau = tau;
    }

    hkReal m_minimum;
    hkReal m_maximum;
    hkReal m_tau;
};

class hkLinearLimitSchema : public hkConstraintSchema {
public:
    // The first two are not used.
    void set(hkReal, hkReal, hkReal minimum, hkReal maximum) // 0x713130
    {
        setHeader(0xb, sizeof(hkLinearLimitSchema), ROWS_LINEAR);
        m_minimum = minimum;
        m_maximum = maximum;
    }

    hkReal m_minimum;
    hkReal m_maximum;
};

// The start of rows that only work while a force lies between two limits.
class hkBeginLimitSchema : public hkConstraintSchema {
public:
    void set(hkReal minimum, hkReal maximum) // 0x713150
    {
        setHeader(0xf, sizeof(hkBeginLimitSchema), ROWS_NONE);
        m_minimum = minimum;
        m_maximum = maximum;
    }

    hkReal m_minimum;
    hkReal m_maximum;
};

class hkEndLimitSchema : public hkConstraintSchema {
public:
    void set() { setHeader(0x10, sizeof(hkEndLimitSchema), ROWS_NONE); } // 0x713170
};

// Where a constraint writes its rows and schemas.
struct hkConstraintOutput {
    void* m_rows;
    void* m_schemas;
};

// The motor of an axis: how hard it turns and how fast.
struct hkAngularMotorInfo {
    hkVector4 m_axis;
    hkReal m_minForce;
    hkReal m_maxForce;
    hkReal m_targetVelocity;
    hkConstraintResult* m_result;
};

struct hkLinearMotorInfo {
    hkVector4 m_pivot;
    hkVector4 m_axis;
    hkReal m_minForce;
    hkReal m_maxForce;
    hkReal m_targetVelocity;
    hkConstraintResult* m_result;
};

// Two axes that shall stay at right angles, and the axis of the turn that brings them there.
struct hkAngularInfo {
    hkVector4 m_perpendicularA;
    hkVector4 m_axisB;
    hkVector4 m_axis;
};

struct hkAngularFrictionInfo {
    const hkVector4* m_axes;
    const hkConstraintResult* m_results;
    hkReal m_maxForce;
    int m_numAxes;
};

struct hkLinearFrictionInfo {
    hkVector4 m_pivot;
    hkVector4 m_axis;
    hkReal m_maxForce;
    const hkConstraintResult* m_results;
};

struct hkLinearInfo {
    hkVector4 m_pivotA;
    hkVector4 m_pivotB;
    hkVector4 m_axis;
};

struct hkLinearLimitInfo {
    hkVector4 m_pivotA;
    hkVector4 m_pivotB;
    hkVector4 m_axis;
    hkReal m_minimum;
    hkReal m_maximum;
};

struct hkAngularLimitInfo {
    hkVector4 m_axis;
    hkReal m_minimum;
    hkReal m_maximum;
    hkReal m_position;
};

// Reads the numbers that the solver keeps in the rows.
hkReal hkGetInverseVirtualMass(const hkAngularRow& row); // 0x7131b0
hkReal hkGetInverseVirtualMass(const hkLinearRow& row);  // 0x7131c0
hkReal hkGetNonDiagonal(const hkLinearRow& rowA, const hkLinearRow& rowB, const hkConstraintInput& input); // 0x7131d0
// Sets the speed of a row that is already written.
void hkSetRightHandSide(hkReal velocity, const hkConstraintInput& input, hkConstraintOutput& output, int numRowsBack); // 0x713320
void hkBeginLimit(hkReal minimum, hkReal maximum, hkConstraintOutput& output); // 0x713350
void hkEndLimit(hkConstraintOutput& output);                                  // 0x713380
// Starts the rows of a constraint.
void hkBeginConstraint(const hkConstraintInput& input, hkConstraintOutput& output,
    hkConstraintResult* results, int sizeOfResult); // 0x7133a0
// Writes only the schema and the speed, for a row that is already there.
void hkAddAngularMotorSchema(const hkAngularMotorInfo& info, const hkConstraintInput& input, hkConstraintOutput& output); // 0x7133e0
void hkAddLinearMotorSchema(const hkLinearMotorInfo& info, const hkConstraintInput& input, hkConstraintOutput& output); // 0x713430
// Fill one row.
void hkBuildLinearRow(const hkSolverBody& bodyA, const hkSolverBody& bodyB, const hkVector4& pivot, const hkVector4& axis,
    hkLinearRow& row); // 0x713480
void hkBuildLinearRow(const hkSolverBody& bodyA, const hkSolverBody& bodyB, const hkVector4& pivotA, const hkVector4& pivotB,
    const hkVector4& axis, const hkReal& positionFactor, hkLinearRow& row); // 0x7136e0
void hkBuildAngularRow(const hkSolverBody& bodyA, const hkSolverBody& bodyB, const hkVector4& axis, hkAngularRow& row); // 0x713970
void hkBuildAngularRow(hkAngularRow& row, const hkVector4& axis, const hkConstraintInput& input); // 0x713b10
void hkBuildLinearRow(hkLinearRow& row, const hkVector4& axis, const hkVector4& pivot, const hkConstraintInput& input); // 0x713cb0
// Write rows with their schemas.
void hkAddAngular(const hkAngularInfo& info, const hkConstraintInput& input, hkConstraintOutput& output);                 // 0x713f10
void hkAddAngularFriction(const hkAngularFrictionInfo& info, const hkConstraintInput& input, hkConstraintOutput& output); // 0x7140f0
void hkAddLinearFriction(const hkLinearFrictionInfo& info, const hkConstraintInput& input, hkConstraintOutput& output);   // 0x714320
void hkAddLinear(const hkLinearInfo& info, const hkConstraintInput& input, hkConstraintOutput& output);                   // 0x7145b0
void hkAddLinearLimit(const hkLinearLimitInfo& info, const hkConstraintInput& input, hkConstraintOutput& output);         // 0x714860
void hkAddAngularLimit(const hkAngularLimitInfo& info, const hkConstraintInput& input, hkConstraintOutput& output);       // 0x714b20
// Keep two points together in every direction.
void hkAddBallAndSocket(const hkTransform& transformA, const hkTransform& transformB, const hkVector4& pivotInA,
    const hkVector4& pivotInB, const hkConstraintInput& input, hkConstraintOutput& output); // 0x714d10
void hkAddBallAndSocket(const hkVector4& pivotA, const hkVector4& pivotB, const hkConstraintInput& input,
    hkConstraintOutput& output); // 0x7150e0
void hkAddAngularMotor(const hkAngularMotorInfo& info, const hkConstraintInput& input, hkConstraintOutput& output); // 0x7153d0
void hkAddLinearMotor(const hkLinearMotorInfo& info, const hkConstraintInput& input, hkConstraintOutput& output);   // 0x715430

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_CONSTRAINT_ROWS_H
