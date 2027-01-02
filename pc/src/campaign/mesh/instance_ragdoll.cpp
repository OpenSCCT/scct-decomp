// instance_ragdoll.cpp -- turns a mesh into a ragdoll of the physics library
#include "ragdoll_views.h"
#include "../actor/pawns.h"
#include "../math/app_math.h"
#include <math.h>

// Keeps the counter of a loop inside the loop, as the standard asks. This compiler needs a switch
// or this macro for it.
#define for if (0) {} else for

#define HAVOK_SCALE 0.01f                   // the physics library counts in metres
#define UNREAL_SCALE 100.f

// The mass of each box of a ragdoll. The name is invented.
extern FLOAT GRagdollMasses[];              // 0x111b17e8

// A vector of the game in the units of the library, the copy of 0xa00e0. The name is invented.
inline void ToHavokVector(const FVector &Vector, FLOAT Scale, hkVector4 &Result)
{
    Result.set(Vector.X * Scale, Vector.Y * Scale, Vector.Z * Scale);
}

// A direction for the library. The name is invented.
inline hkVector4 HavokAxis(const FVector &V)
{
    hkVector4 Result;
    ToHavokVector(V, 1.f, Result);
    return Result;
}

// The place of a body in units of the game, the copy of 0x8a9e0. The name is invented.
inline void FromHavokTransform(const hkTransform &T, FLOAT Scale, FMatrix &Result)
{
    Result.M[0][0] = T.m_rotation(0, 0);
    Result.M[1][0] = T.m_rotation(1, 0);
    Result.M[2][0] = T.m_rotation(2, 0);
    Result.M[0][1] = T.m_rotation(0, 1);
    Result.M[1][1] = T.m_rotation(1, 1);
    Result.M[2][1] = T.m_rotation(2, 1);
    Result.M[0][2] = T.m_rotation(0, 2);
    Result.M[1][2] = T.m_rotation(1, 2);
    Result.M[2][2] = T.m_rotation(2, 2);
    Result.M[0][3] = 0.f;
    Result.M[1][3] = 0.f;
    Result.M[2][3] = 0.f;
    Result.M[3][3] = 1.f;
    Result.M[3][0] = T.m_translation(0) * Scale;
    Result.M[3][1] = T.m_translation(1) * Scale;
    Result.M[3][2] = T.m_translation(2) * Scale;
}

// FVector::Normalize: makes the length 1. Returns 0 for a vector that is too short.
inline UBOOL FVector::Normalize()
{
    DOUBLE SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8) {
        FLOAT Scale = 1.f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// USkeletalMeshInstance::CoordsFromSpace: Coords are given inside Space, the result where Space is
// given, 0xc9810. The name is invented. The body stands here because retail's schedule of the copy
// at the end of InitRagdoll shows that the compiler knew it.
inline FCoords USkeletalMeshInstance::CoordsFromSpace(const FCoords &Coords, const FCoords &Space)
{
    FCoords Result = Coords.Transpose() * Space;
    Result.Origin = Coords.Origin.TransformPointBy(Space);
    return Result;
}

// USkeletalMeshInstance::InitRagdoll: makes a body of each box of the mesh where its bone is now,
// and the joints between them. Invented name, after the caller's timer "TtUE: Init Ragdoll Actor".
void USkeletalMeshInstance::InitRagdoll()
{
    UHkLevelData *Physics = (UHkLevelData *)Owner->XLevel->unk_39a8;
    USkeletalMesh *Mesh = GetMesh();
    Owner->SetCollisionSize(Owner->CollisionRadius, 15.f, 0);
    BoneAdjustments.Empty();
    BoneDirections.Empty();

    for (INT i = 0; i < Mesh->RagdollBoxes.Num(); i++) {
        FRagdollBox &Box = Mesh->RagdollBoxes(i);
        FRagdollBody NewBody;
        NewBody.Bone = Box.Bone;
        FCoords Local = BoneCoords(Box.Bone);
        FVector Location = (Local * RootCoords).Origin;
        FCoords World = Local.Transpose() * RootCoords;
        FVector Center = Location + Box.Offset.TransformVectorBy(World.Transpose());
        FRotator Rotation = World.OrthoRotation();
        FVector LastLocation = LastBonePositions(Box.Bone).TransformPointBy(RootCoords);
        FVector Velocity = Owner->Velocity;
        if (AimDeltaTime != 0.f) {
            FVector BoneVelocity = Location - LastLocation;
            BoneVelocity /= AimDeltaTime;
            if (BoneVelocity.Size() > 300.f)
                BoneVelocity.SetSize(300.f);
            Velocity += BoneVelocity;
        }

        hkVector4 HalfExtents(Box.Extent.X * HAVOK_SCALE, Box.Extent.Y * HAVOK_SCALE,
                              Box.Extent.Z * HAVOK_SCALE);
        hkBoxShape *Shape = new hkBoxShape(HalfExtents, hkConvexShape::s_defaultRadius);
        Shape->m_radius = 0.01f;
        hkRigidBodyCinfo Info;
        Info.m_shape = Shape;
        hkMassProperties MassProperties;
        hkComputeBoxMassProperties(HalfExtents, GRagdollMasses[i], MassProperties);
        Info.m_mass = GRagdollMasses[i];
        Info.m_inertia = MassProperties.m_inertia;
        Info.m_motionType = 4;
        Info.m_collisionFilterInfo = 8;
        Info.m_linearDamping = Info.m_angularDamping = 0.05f;
        hkTransform Transform;
        GetHavokTransform(Center, Rotation, HAVOK_SCALE, Transform);
        Info.m_position = Transform.m_translation;
        {
            hkQuaternion Turn;
            Turn.setFromRotation(Transform.m_rotation);
            Info.m_rotation = Turn;
        }
        ToHavokVector(Velocity, HAVOK_SCALE, Info.m_linearVelocity);

        hkRigidBody *Body = new hkRigidBody(Info);
        NewBody.Body = Body;
        Shape->m_userData = (int)Owner;
        Shape->removeReference();
        Body->setMotionType(4);
        Physics->World->addEntity(Body);
        RagdollBodies.AddItem(NewBody);
    }

    new(L"UnrealEntityListener") UnrealEntityListener(RagdollBodies, Owner);

    for (INT i = 0; i < Mesh->RagdollHinges.Num(); i++) {
        FRagdollHinge Hinge = Mesh->RagdollHinges(i);
        FRagdollBox &BoxA = Mesh->RagdollBoxes(Hinge.BoxA);
        FRagdollBox &BoxB = Mesh->RagdollBoxes(Hinge.BoxB);

        FCoords LocalB = BoneCoords(BoxB.Bone);
        FVector LocationB = (LocalB * RootCoords).Origin;
        FCoords WorldB = LocalB.Transpose() * RootCoords;
        LocationB += BoxB.Offset.TransformVectorBy(WorldB.Transpose());
        FVector Pivot = LocationB + Hinge.PivotB.TransformVectorBy(WorldB.Transpose());

        FCoords LocalA = BoneCoords(BoxA.Bone);
        FVector LocationA = (LocalA * RootCoords).Origin;
        FCoords WorldA = LocalA.Transpose() * RootCoords;
        LocationA += BoxA.Offset.TransformVectorBy(WorldA.Transpose());
        Hinge.PivotA = (Pivot - LocationA).TransformVectorBy(WorldA);

        FVector PerpWorld;
        PerpWorld = Hinge.PerpB.TransformVectorBy(WorldB.Transpose());
        FVector PerpB = PerpWorld.TransformVectorBy(WorldA);
        FLOAT PoseAngle = appAcos(Clamp(PerpB.SafeNormal() | Hinge.PerpA.SafeNormal(), -1.f, 1.f));
        FLOAT RestAngle = appAcos(Clamp(Hinge.PerpB.SafeNormal() | Hinge.PerpA.SafeNormal(),
                                        -1.f, 1.f));
        FLOAT Angle = PoseAngle * (1.f - Hinge.RestBlend) + RestAngle * Hinge.RestBlend;
        if (Angle < Hinge.MinAngle)
            Hinge.MinAngle = Angle;
        if (Angle > Hinge.MaxAngle)
            Hinge.MaxAngle = Angle;

        hkPoweredHingeConstraint::Cinfo Info;
        hkVector4 PivotInA;
        ToHavokVector(Hinge.PivotA, HAVOK_SCALE, PivotInA);
        hkVector4 PivotInB;
        ToHavokVector(Hinge.PivotB, HAVOK_SCALE, PivotInB);
        hkVector4 AxleInA = HavokAxis(Hinge.AxleA);
        hkVector4 AxleInB = HavokAxis(Hinge.AxleB);
        hkVector4 PerpInA = HavokAxis(Hinge.PerpA);
        hkVector4 PerpInB = HavokAxis(Hinge.PerpB);
        Info.setInBodySpace(RagdollBodies(Hinge.BoxA).Body, RagdollBodies(Hinge.BoxB).Body,
                            PivotInA, PivotInB, AxleInA, AxleInB, PerpInA, PerpInB);
        Info.m_minAngle = Hinge.MinAngle;
        Info.m_maxAngle = Hinge.MaxAngle;
        Info.m_maxFrictionTorque = Hinge.MaxFriction;
        hkPoweredHingeConstraint *Constraint = new hkPoweredHingeConstraint(Info);
        hkSpringDamperMotor *Motor = new hkSpringDamperMotor();
        Motor->m_targetPosition = Angle;
        Motor->m_invSpringConstant = 1.f / Hinge.MotorStrength;
        Motor->m_damping = Hinge.MotorDamping;
        Motor->m_maxForce = 3.402823466e+38f;
        Constraint->setMotor(Motor);
        Constraint->m_ignoreLimits = false;
        Constraint->m_motorActive = true;
        Motor->removeReference();
        Physics->World->addConstraint(Constraint);
        RagdollHinges.AddItem(Constraint);
    }
    for (INT i = 0; i < Mesh->RagdollJoints.Num(); i++) {
        FRagdollJoint Joint = Mesh->RagdollJoints(i);
        FRagdollBox &BoxA = Mesh->RagdollBoxes(Joint.BoxA);
        FRagdollBox &BoxB = Mesh->RagdollBoxes(Joint.BoxB);

        FCoords LocalB = BoneCoords(BoxB.Bone);
        FVector LocationB = (LocalB * RootCoords).Origin;
        FCoords WorldB = LocalB.Transpose() * RootCoords;
        LocationB += BoxB.Offset.TransformVectorBy(WorldB.Transpose());
        FVector Pivot = LocationB + Joint.PivotB.TransformVectorBy(WorldB.Transpose());

        FCoords LocalA = BoneCoords(BoxA.Bone);
        FVector LocationA = (LocalA * RootCoords).Origin;
        FCoords WorldA = LocalA.Transpose() * RootCoords;
        LocationA += BoxA.Offset.TransformVectorBy(WorldA.Transpose());
        Joint.PivotA = (Pivot - LocationA).TransformVectorBy(WorldA);

        FVector WorldTwist = Joint.TwistAxisA.TransformVectorBy(WorldA.Transpose());
        FVector TwistAxis = WorldTwist.TransformVectorBy(WorldB);
        TwistAxis = Joint.TwistAxisB * Joint.RestBlend + TwistAxis * (1.f - Joint.RestBlend);
        TwistAxis.Normalize();
        FVector WorldPlane = Joint.PlaneAxisA.TransformVectorBy(WorldA.Transpose());
        FVector PlaneAxis = WorldPlane.TransformVectorBy(WorldB);
        PlaneAxis = Joint.PlaneAxisB * Joint.RestBlend + PlaneAxis * (1.f - Joint.RestBlend);
        PlaneAxis.Normalize();

        hkPoweredRagdollConstraint::Cinfo Info;
        Info.m_planeMinAngle = sinf(Joint.PlaneMinAngle);
        Info.m_planeMaxAngle = sinf(Joint.PlaneMaxAngle);
        Info.m_twistMinAngle = Joint.TwistMinAngle;
        Info.m_twistMaxAngle = Joint.TwistMaxAngle;
        hkVector4 TwistInA = HavokAxis(Joint.TwistAxisA);
        hkVector4 TwistInB = HavokAxis(Joint.TwistAxisB);
        hkVector4 PlaneInA = HavokAxis(Joint.PlaneAxisA);
        hkVector4 PlaneInB = HavokAxis(Joint.PlaneAxisB);
        hkVector4 PivotInA;
        ToHavokVector(Joint.PivotA, HAVOK_SCALE, PivotInA);
        hkVector4 PivotInB;
        ToHavokVector(Joint.PivotB, HAVOK_SCALE, PivotInB);
        Info.setInBodySpace(RagdollBodies(Joint.BoxA).Body, RagdollBodies(Joint.BoxB).Body,
                            PivotInA, PivotInB, PlaneInA, PlaneInB, TwistInA, TwistInB);

        // The cone is turned to the middle of its two limits.
        FLOAT ConeMax = Joint.ConeMaxAngle;
        FLOAT ConeMin = Joint.ConeMinAngle;
        {
            hkQuaternion Turn;
            Turn.setAxisAngle(Info.m_planeAxisInB, -((ConeMin + ConeMax) * 0.5f));
            hkVector4 &Axis = Info.m_twistAxisInB;
            Axis.setRotated(Turn, Axis);
        }
        Info.m_coneMinAngle = cosf((ConeMax - ConeMin) * 0.5f);

        hkPoweredRagdollConstraint *Constraint = new hkPoweredRagdollConstraint(Info);
        hkSpringDamperMotor *Motor = new hkSpringDamperMotor();
        Motor->m_targetPosition = 0.f;
        Motor->m_invSpringConstant = 1.f / Joint.MotorStrength;
        Motor->m_damping = Joint.MotorDamping;
        Motor->m_maxForce = 3.402823466e+38f;
        Constraint->setTwistMotor(Motor);
        Constraint->setConeMotor(Motor);
        Constraint->setPlaneMotor(Motor);
        Motor->removeReference();

        FVector X = WorldA.XAxis.TransformVectorBy(WorldB);
        hkVector4 AxisX = HavokAxis(X);
        FVector Y = WorldA.YAxis.TransformVectorBy(WorldB);
        hkVector4 AxisY = HavokAxis(Y);
        FVector Z = WorldA.ZAxis.TransformVectorBy(WorldB);
        hkVector4 AxisZ = HavokAxis(Z);

        hkRotation Target;
        Target.m_column0 = AxisX;
        Target.m_column1 = AxisY;
        Target.m_column2 = AxisZ;
        Constraint->setTargetRotation(Target);
        Physics->World->addConstraint(Constraint);
        RagdollJoints.AddItem(Constraint);
    }

    FVector Extent(2.5f, 2.5f, 2.5f);
    FCoords CoordsA, CoordsB;
    for (INT i = 0; i < SeparatedPairs.Num(); i++) {
        hkRigidBody *Body = RagdollBodies(SeparatedPairs(i).BoxA).Body;
        Body->m_collidable.m_collisionFilterInfo = 9;
        Physics->World->updateEntityContacts(Body, true);
        Body->activate();
    }

    for (INT i = 0; i < Mesh->RagdollPairs.Num(); i++) {
        FRagdollPair &Pair = Mesh->RagdollPairs(i);
        hkRigidBody *BodyA = RagdollBodies(Pair.BoxA).Body;
        hkRigidBody *BodyB = RagdollBodies(Pair.BoxB).Body;
        FMatrix MatrixA;
        FromHavokTransform(BodyA->getTransform(), UNREAL_SCALE, MatrixA);

        CoordsA = MatrixA.Coords();
        FMatrix MatrixB;
        FromHavokTransform(BodyB->getTransform(), UNREAL_SCALE, MatrixB);

        CoordsB = MatrixB.Coords();
        UBOOL bFound = 0;
        for (INT j = 0; j < SeparatedPairs.Num(); j++) {
            if (SeparatedPairs(j).BoxA == Pair.BoxB) {
                bFound = 1;
                break;
            }
        }
        FCheckResult Hit(1.f);
        Owner->XLevel->SingleLineCheck(Hit, Owner, CoordsA.Origin, CoordsB.Origin, 0x803f, Extent);
        if (bFound || (Hit.Actor && Hit.Actor->ColFlagHavok >= ECF_Block)) {
            SeparatedPairs.AddItem(Pair);
            BodyA->m_collidable.m_collisionFilterInfo = 9;
            Physics->World->updateEntityContacts(BodyA, true);
            BodyA->activate();
        }
    }

    if (Owner->bIsPawn) {
        FCoords Pelvis = CoordsFromSpace(BoneCoords(1), RootCoords);
        ((APawn *)Owner)->m_prevPos = Pelvis.Origin;
    }
}
