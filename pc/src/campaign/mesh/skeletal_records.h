// skeletal_records.h -- the parts of a skeletal mesh as its package stores them
//
// The names of the records follow what their serializers and their neighbours show. All of them are invented.
#ifndef CAMPAIGN_MESH_SKELETAL_RECORDS_H
#define CAMPAIGN_MESH_SKELETAL_RECORDS_H

#include "../core/containers.h"
#include "../level/primitive.h"

class FRawIndexBuffer;

// A place and a turn: 0x1c bytes
struct FPlaceAndTurn {
    FVector Position;
    FQuat   Quat;

    FPlaceAndTurn() {}              // 0xcd000
};

// A corner of a triangle with the material, 0x10 bytes
struct FSkinTriangle {
    BYTE  Material;
    INT   unk_4;
    INT   unk_8;
    INT   unk_c;
};

// A vertex of the smooth parts: 0x24 bytes
struct FSkinVertex {
    FVector Position;               // 0x0
    short   U;                      // 0xc, in 1/2048
    short   V;                      // 0xe
    DWORD   Bones;                  // 0x10, one byte each
    DWORD   Weights;                // 0x14
    DWORD   Normal;                 // 0x18, one byte each
    DWORD   unk_1c;
    DWORD   unk_20;
};

// A number and two vectors: 0x1c bytes
struct FNumberedVectors {
    INT     Number;
    FVector A;
    FVector B;
};

// The joint between two bodies of a ragdoll, without a cone: 0x78 bytes
struct FRagdollHinge {
    INT     BodyA;                  // 0x0
    INT     BodyB;                  // 0x4
    FVector PivotA;                 // 0x8
    FVector PivotB;                 // 0x14
    FVector AxisA;                  // 0x20
    FVector AxisB;                  // 0x2c
    FVector NormalA;                // 0x38
    FVector NormalB;                // 0x44
    FLOAT   MinAngle;               // 0x50
    FLOAT   MaxAngle;               // 0x54
    FLOAT   Friction;               // 0x58
    FLOAT   unk_5c;
    FLOAT   unk_60;
    FLOAT   unk_64;
    FLOAT   unk_68;
    FLOAT   unk_6c;
    FLOAT   unk_70;
    INT     unk_74;
};

// The joint between two bodies of a ragdoll: 0x88 bytes
struct FRagdollJoint {
    INT     BodyA;                  // 0x0
    INT     BodyB;                  // 0x4
    FVector PivotA;                 // 0x8
    FVector PivotB;                 // 0x14
    FVector AxisA;                  // 0x20
    FVector AxisB;                  // 0x2c
    FVector NormalA;                // 0x38
    FVector NormalB;                // 0x44
    FLOAT   ConeAngle;              // 0x50
    FLOAT   PlaneMinAngle;          // 0x54
    FLOAT   PlaneMaxAngle;          // 0x58
    FLOAT   TwistMinAngle;          // 0x5c
    FLOAT   TwistMaxAngle;          // 0x60
    FLOAT   Friction;               // 0x64
    FLOAT   unk_68;
    FLOAT   unk_6c;
    FLOAT   unk_70;
    FLOAT   unk_74;
    FLOAT   unk_78;
    FLOAT   unk_7c;
    FLOAT   unk_80;
    INT     unk_84;
};

// Pairs of numbers: 8 bytes
struct FNumberPair {
    INT A;
    INT B;
};
struct FNumberPair2 {
    INT A;
    INT B;
};
struct FNumberPair3 {
    INT A;
    INT B;
};

// A number and a place: 0x10 bytes
struct FNumberedPoint {
    INT     Number;
    FVector Point;
};
struct FNumberedPoint2 {
    INT     Number;
    FVector Point;
};

// Four numbers: 0x10 bytes
struct FFourNumbers {
    INT A;
    INT B;
    INT C;
    INT D;
};

// A named bone that hangs on another one, 0x10 bytes
struct FNamedAttachment {
    FName Name;
    INT   unk_4;
    INT   unk_8;
    BYTE  unk_c;
};

// A name and two numbers: 0xc bytes
struct FNamedRange {
    FName Name;
    INT   First;
    INT   Count;
};

// Two short numbers
struct FWordPair {
    _WORD A;
    _WORD B;
};

// Eight short numbers: 0x10 bytes
struct FEightWords {
    _WORD A;
    _WORD B;
    _WORD C;
    _WORD D;
    _WORD E;
    _WORD F;
    _WORD G;
    _WORD H;
};

// The place of a bone at its parent: 0x2c bytes
struct FJointPlace {
    FQuat   Orientation;            // 0x0
    FVector Position;               // 0x10
    FLOAT   Length;                 // 0x1c
    FLOAT   XSize;                  // 0x20
    FLOAT   YSize;                  // 0x24
    FLOAT   ZSize;                  // 0x28
};

// A bone of the reference skeleton: 0x40 bytes
struct FSkeletonBone {
    FName       Name;               // 0x0
    DWORD       Flags;              // 0x4
    FJointPlace Place;              // 0x8
    INT         ParentIndex;        // 0x34
    INT         NumChildren;        // 0x38
    DWORD       unk_3c;
};

// A name with a place and a turn: 0x20 bytes
struct FNamedPlace {
    FName   Name;
    FVector Position;
    FQuat   Orientation;
};

// A kind and a vector: 0x10 bytes
struct FTypedVector {
    BYTE    Type;
    FVector Vector;
};
struct FTypedVector2 {
    BYTE    Type;
    FVector Vector;
};

// A body of a ragdoll: 0x4c bytes
struct FRagdollBody {
    INT     unk_0;
    INT     unk_4;
    INT     unk_8;
    INT     unk_c;
    FVector unk_10;
    FVector unk_1c;
    FLOAT   unk_28;
    FLOAT   unk_2c;
    INT     unk_30;
    INT     unk_34;
    INT     unk_38;
    INT     unk_3c;
    INT     unk_40;
    INT     unk_44;
    INT     unk_48;
};

// A shape that hangs on a bone: 0x48 bytes
struct FBoneShape {
    INT     unk_0;
    INT     unk_4;
    INT     unk_8;
    FVector unk_c;
    FLOAT   unk_18;
    FLOAT   unk_1c;
    FVector unk_20;
    FVector unk_2c;
    FVector unk_38;
    FLOAT   unk_44;
};

// Eight numbers, of which four in the middle are not saved: 0x30 bytes
struct FPartlySaved {
    INT unk_0;
    INT unk_4;
    INT unk_8;
    INT unk_c;
    INT unk_10[4];
    INT unk_20;
    INT unk_24;
    INT unk_28;
    INT unk_2c;
};

#endif // CAMPAIGN_MESH_SKELETAL_RECORDS_H
