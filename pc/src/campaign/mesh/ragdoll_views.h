// ragdoll_views.h -- what a skeletal mesh knows about its ragdoll, and the parts of two classes that hold it
//
// The names of the structures and of their members are invented unless a comment says more.
#ifndef CAMPAIGN_MESH_RAGDOLL_VIEWS_H
#define CAMPAIGN_MESH_RAGDOLL_VIEWS_H

// The library defines the placement new first and without a guard.
#include "../lib/havok/hk_array.h"
#define __PLACEMENT_NEW_INLINE

#include "../level/check_result.h"
#include "../level/level.h"
#include "../level/primitive.h"
#include "../lib/havok/constraints/limited_hinge_constraint.h"
#include "../lib/havok/constraints/motors.h"
#include "../lib/havok/constraints/ragdoll_constraint.h"
#include "../lib/havok/hk_world.h"
#include "../lib/havok/mass_properties.h"
#include "../lib/havok/rigid_body.h"
#include "../lib/havok/shapes.h"

// One box of a ragdoll: 0x1c bytes.
struct FRagdollBox {
    INT     Bone;                           // 0x00
    FVector Offset;                         // 0x04, the middle of the box at the bone
    FVector Extent;                         // 0x10
};

// A joint that bends like a knee: 0x78 bytes.
struct FRagdollHinge {
    INT     BoxA;                           // 0x00, into RagdollBoxes
    INT     BoxB;                           // 0x04
    FVector PivotA;                         // 0x08, found when the ragdoll is made
    FVector PivotB;                         // 0x14
    FVector AxleA;                          // 0x20
    FVector AxleB;                          // 0x2c
    FVector PerpA;                          // 0x38
    FVector PerpB;                          // 0x44
    FLOAT   MinAngle;                       // 0x50
    FLOAT   MaxAngle;                       // 0x54
    FLOAT   MaxFriction;                    // 0x58
    FLOAT   MotorDamping;                   // 0x5c
    FLOAT   MotorStrength;                  // 0x60
    BYTE    unk_64[0x10];
    FLOAT   RestBlend;                      // 0x74, 0: the motor keeps the pose of the animation, 1: that of the mesh
};

// A joint that bends like a shoulder: 0x88 bytes.
struct FRagdollJoint {
    INT     BoxA;                           // 0x00, into RagdollBoxes
    INT     BoxB;                           // 0x04
    FVector PivotA;                         // 0x08, found when the ragdoll is made
    FVector PivotB;                         // 0x14
    FVector PlaneAxisA;                     // 0x20
    FVector PlaneAxisB;                     // 0x2c
    FVector TwistAxisA;                     // 0x38
    FVector TwistAxisB;                     // 0x44
    FLOAT   PlaneMinAngle;                  // 0x50
    FLOAT   PlaneMaxAngle;                  // 0x54
    FLOAT   TwistMinAngle;                  // 0x58
    FLOAT   TwistMaxAngle;                  // 0x5c
    FLOAT   ConeMinAngle;                   // 0x60
    FLOAT   ConeMaxAngle;                   // 0x64
    FLOAT   MaxFriction;                    // 0x68
    FLOAT   MotorDamping;                   // 0x6c
    FLOAT   MotorStrength;                  // 0x70
    BYTE    unk_74[0x10];
    FLOAT   RestBlend;                      // 0x84
};

// Two boxes that may be on different sides of a wall: 8 bytes.
struct FRagdollPair {
    INT BoxA;                               // into RagdollBoxes
    INT BoxB;
};

// A box as a body of the physics world: 8 bytes.
struct FRagdollBody {
    BYTE         Bone;
    hkRigidBody *Body;
};

// VIEW: part of hkPoweredHingeConstraint, a name in the library's class table (0x1131ba90)
class hkPoweredHingeConstraint : public hkLimitedHingeConstraint {
public:
    struct Cinfo : public hkLimitedHingeConstraint::Cinfo {
        Cinfo(); // 0x55d140

        hkMotorController* m_motor;
        hkBool m_ignoreLimits;
        hkBool m_motorActive;
    };

    hkPoweredHingeConstraint(const Cinfo& cinfo); // 0x55c720

    void setMotor(hkMotorController* motor)
    {
        motor->addReference();
        if (m_motor) {
            m_motor->removeReference();
        }
        m_motor = motor;
    }

    hkBool m_motorActive;
    int unk_e4;
    hkMotorController* m_motor;
    hkBool m_ignoreLimits;
};

// VIEW: part of hkPoweredRagdollConstraint, a name in the library's class table (0x1131bb08)
class hkPoweredRagdollConstraint : public hkRagdollConstraint {
public:
    struct Cinfo : public hkRagdollConstraint::Cinfo {
        Cinfo(); // 0x55f350

        hkMotorController* m_twistMotor;
        hkMotorController* m_coneMotor;
        hkMotorController* m_planeMotor;
        hkBool m_autoComputeTargetFrameB;
        hkMatrix3 m_targetFrameAinB;
    };

    hkPoweredRagdollConstraint(const Cinfo& cinfo); // 0x55f2b0

    void setTwistMotor(hkMotorController* motor); // 0x55e480
    void setConeMotor(hkMotorController* motor);  // 0x55e4d0
    void setPlaneMotor(hkMotorController* motor); // 0x55e520
    // Where the motors turn the body A, as it is seen from the body B.
    void setTargetRotation(const hkRotation& rotation); // 0x55e9f0

    hkMotorController* m_twistMotor;
    hkMotorController* m_coneMotor;
    hkMotorController* m_planeMotor;
    int unk_ec;
    hkRotation m_targetFrameAinB;
};

// VIEW: part of the physics object of a level (Engine.HkLevelData)
class UHkLevelData : public UObject {
public:
    hkWorld *World;                         // 0x28
};

// Tells the actor what its bodies meet: 0x10 bytes, allocated as "UnrealEntityListener"
class UnrealEntityListener {
public:
    UnrealEntityListener(TArray<FRagdollBody> &Bodies, AActor *Owner);                      // 0x1b6e10

    BYTE unk_0[0x10];
};

// The functions of the library that its headers hold. The mesh file sees their bodies: retail moves the stores of
// constants into their arguments out of the loops.

// hkVector4::setRotated: turns a direction by a quaternion, 0xd7570
inline void hkVector4::setRotated(const hkQuaternion& rotation, const hkVector4& direction)
{
    const hkVector4& q = rotation.m_vector;
    hkReal scale = 2.0f * (q.w * q.w) - 1.0f;
    hkReal dot = 2.0f * (q.x * direction.x + q.y * direction.y + q.z * direction.z);
    hkReal twice = 2.0f * q.w;
    hkVector4 cross;
    cross.setCross(q, direction);
    setMul(scale, direction);
    addMul(dot, q);
    addMul(twice, cross);
}

// hkLimitedHingeConstraint::Cinfo::setInBodySpace: takes the hinge as it lies in the bodies, 0xa2000
inline void hkLimitedHingeConstraint::Cinfo::setInBodySpace(hkRigidBody* bodyA, hkRigidBody* bodyB,
    const hkVector4& pivotA, const hkVector4& pivotB, const hkVector4& axleA, const hkVector4& axleB,
    const hkVector4& perpToAxleA, const hkVector4& perpToAxleB)
{
    m_bodyA = bodyA;
    m_bodyB = bodyB;
    m_pivotInA = pivotA;
    m_pivotInB = pivotB;
    m_axleInA = axleA;
    m_axleInB = axleB;
    m_axleInA.normalize3();
    m_axleInB.normalize3();
    m_perpToAxleInA2 = perpToAxleA;
    m_perpToAxleInA2.normalize3();
    m_perpToFreeAxisInB = perpToAxleB;
    m_perpToFreeAxisInB.normalize3();
    m_perpToAxleInA1.setCross(m_perpToAxleInA2, m_axleInA);
}

// hkRagdollConstraint::Cinfo::setInBodySpace: takes the axes as they lie in the bodies, 0xcb340
inline void hkRagdollConstraint::Cinfo::setInBodySpace(hkRigidBody* bodyA, hkRigidBody* bodyB,
    const hkVector4& pivotA, const hkVector4& pivotB, const hkVector4& planeAxisA, const hkVector4& planeAxisB,
    const hkVector4& twistAxisA, const hkVector4& twistAxisB)
{
    m_bodyA = bodyA;
    m_bodyB = bodyB;
    m_pivotInA = pivotA;
    m_pivotInB = pivotB;
    m_planeAxisInA = planeAxisA;
    m_planeAxisInA.normalize3();
    m_planeAxisInB = planeAxisB;
    m_planeAxisInB.normalize3();
    m_twistAxisInA = twistAxisA;
    m_twistAxisInA.normalize3();
    m_twistAxisInB = twistAxisB;
    m_twistAxisInB.normalize3();
}

// FCoords::FCoords: a place with the axes of the world
inline FCoords::FCoords(const FVector &InOrigin)
    : Origin(InOrigin), XAxis(1.f, 0.f, 0.f), YAxis(0.f, 1.f, 0.f), ZAxis(0.f, 0.f, 1.f)
{
}

// FMatrix::Coords: the coordinate system that a matrix stands for, 0x8a200
inline FCoords FMatrix::Coords()
{
    FCoords Result;
    Result.XAxis = FVector(M[0][0], M[1][0], M[2][0]);
    Result.YAxis = FVector(M[0][1], M[1][1], M[2][1]);
    Result.ZAxis = FVector(M[0][2], M[1][2], M[2][2]);
    Result.Origin = FVector(M[3][0], M[3][1], M[3][2]);
    return Result;
}

// A place and a turn as the physics library keeps them, with lengths times Scale. 0xcc780
inline void GetHavokTransform(const FVector &Location, const FRotator &Rotation, FLOAT Scale, hkTransform &Result)
{
    FCoords Coords(FVector(0.f, 0.f, 0.f));
    Coords *= Rotation;
    Result.m_rotation.m_column0.x = Coords.XAxis.X;
    Result.m_rotation.m_column0.y = Coords.YAxis.X;
    Result.m_rotation.m_column0.z = Coords.ZAxis.X;
    Result.m_rotation.m_column1.x = Coords.XAxis.Y;
    Result.m_rotation.m_column1.y = Coords.YAxis.Y;
    Result.m_rotation.m_column1.z = Coords.ZAxis.Y;
    Result.m_rotation.m_column2.x = Coords.XAxis.Z;
    Result.m_rotation.m_column2.y = Coords.YAxis.Z;
    Result.m_rotation.m_column2.z = Coords.ZAxis.Z;
    Result.m_translation.x = Scale * Location.X;
    Result.m_translation.y = Scale * Location.Y;
    Result.m_translation.z = Scale * Location.Z;
}

class USkeletalMeshInstance;
class UMeshInstance;

// VIEW: part of USkeletalMesh, to be joined with skeletal_mesh.h
class USkeletalMesh : public UPrimitive {
public:
    BYTE                  unk_54[0x31c - 0x54];
    TArray<FRagdollBox>   RagdollBoxes;     // 0x31c
    TArray<FRagdollHinge> RagdollHinges;    // 0x328
    TArray<FRagdollJoint> RagdollJoints;    // 0x334
    TArray<FRagdollPair>  RagdollPairs;     // 0x340
};

// VIEW: part of UMeshInstance and ULodMeshInstance, to be joined with skeletal_mesh.h
class ULodMeshInstance : public UPrimitive {
public:
    virtual AActor *GetActor();                                                             // 32
    virtual void SetActor(AActor *NewOwner);                                                // 33
    virtual USkeletalMesh *GetMesh();                                                       // 34

    BYTE    unk_54[4];
    AActor *Owner;                          // 0x58
    BYTE    unk_5c[0x1c];
};

// VIEW: part of USkeletalMeshInstance, to be joined with skeletal_mesh.h
class USkeletalMeshInstance : public ULodMeshInstance {
public:
    BYTE                  unk_78[0x2c];
    TSArray<INT>          BoneAdjustments;  // 0xa4
    TSArray<INT>          BoneDirections;   // 0xac
    BYTE                  unk_b4[0xd4];
    TSArray<FCoords>      BoneCoords;       // 0x188
    BYTE                  unk_190[4];
    TSArray<FVector>      LastBonePositions; // 0x194, in the space of the mesh
    BYTE                  unk_19c[4];
    FCoords               RootCoords;       // 0x1a0
    BYTE                  unk_1d0[0x44];
    TArray<FRagdollBody>  RagdollBodies;    // 0x214, one for each of RagdollBoxes
    TArray<hkPoweredHingeConstraint *> RagdollHinges;   // 0x220
    TArray<hkPoweredRagdollConstraint *> RagdollJoints; // 0x22c
    BYTE                  unk_238[0x18];
    TArray<FRagdollPair>  SeparatedPairs;   // 0x250, the pairs with a wall between them
    BYTE                  unk_25c[0x88];
    FLOAT                 AimDeltaTime;     // 0x2e4

    FCoords CoordsFromSpace(const FCoords &Coords, const FCoords &Space);                   // 0xc9810
    void InitRagdoll();                                                                     // 0xf93b0
};

#endif // CAMPAIGN_MESH_RAGDOLL_VIEWS_H
