// skeletal_record_archives.cpp -- how the parts of a skeletal mesh are read from and written to a package
#include "skeletal_records.h"

// operator<<: the four parts of a turn
inline FArchive &operator<<(FArchive &Ar, FQuat &Quat)
{
    return Ar << Quat.X << Quat.Y << Quat.Z << Quat.W;
}

// operator<<: a triangle with its material. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FSkinTriangle &Triangle)
{
    return Ar << Triangle.Material << Triangle.unk_4 << Triangle.unk_8 << Triangle.unk_c;
}

// operator<<: a place, then a turn. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FPlaceAndTurn &Place)
{
    return Ar << Place.Position << Place.Quat;
}

// PackUnit: a number of -1..1 as a byte. The name is invented.
inline INT PackUnit(FLOAT Value)
{
    return (INT)(Value * 127.5f + 128.f);
}

// ClampToShort: a number held in the range of a short. The name is invented.
inline INT ClampToShort(INT Value)
{
    return Value < -32768 ? -32768 : Value > 32767 ? 32767 : Value;
}

// operator<<: a vertex of the smooth parts. Packages before version 57 keep the coordinates and the normal as floats.
FArchive &operator<<(FArchive &Ar, FSkinVertex &Vertex)
{
    if (Ar.GetPackageVer() < 57) {
        FVector Normal;
        FLOAT U, V;
        Ar << Vertex.Position << Normal << U << V;
        Vertex.U = ClampToShort((INT)(U * 2048.f));
        Vertex.V = ClampToShort((INT)(V * 2048.f));
        Vertex.Bones = 0;
        Vertex.Weights = 0;
        Vertex.Normal = (((PackUnit(Normal.X) << 8) | PackUnit(Normal.Y)) << 8) | PackUnit(Normal.Z);
        Vertex.unk_1c = 0;
        Vertex.unk_20 = 0;
    } else {
        Ar << Vertex.Position << Vertex.U << Vertex.V << Vertex.Bones << Vertex.Weights << Vertex.Normal << Vertex.unk_1c
           << Vertex.unk_20;
    }
    return Ar;
}

// operator<<: a number and two vectors. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FNumberedVectors &Item)
{
    return Ar << Item.Number << Item.A << Item.B;
}

// operator<<: a hinge of a ragdoll. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FRagdollHinge &Hinge)
{
    Ar << Hinge.BodyA << Hinge.BodyB << Hinge.PivotA << Hinge.PivotB << Hinge.AxisA << Hinge.AxisB << Hinge.NormalA
       << Hinge.NormalB << Hinge.MinAngle << Hinge.MaxAngle << Hinge.Friction;
    if (Ar.GetPackageVer() >= 24)
        Ar << Hinge.unk_5c << Hinge.unk_60 << Hinge.unk_64 << Hinge.unk_68 << Hinge.unk_6c << Hinge.unk_70;
    else {
        Hinge.unk_5c = 7500.f;
        Hinge.unk_60 = 100000.f;
        Hinge.unk_64 = 7500.f;
        Hinge.unk_68 = 100000.f;
        Hinge.unk_6c = 1.f;
        Hinge.unk_70 = 1.f;
    }
    if (Ar.GetPackageVer() >= 36)
        Ar << Hinge.unk_74;
    else
        Hinge.unk_74 = 0;
    return Ar;
}

// operator<<: a joint of a ragdoll. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FRagdollJoint &Joint)
{
    Ar << Joint.BodyA << Joint.BodyB << Joint.PivotA << Joint.PivotB << Joint.AxisA << Joint.AxisB << Joint.NormalA
       << Joint.NormalB << Joint.ConeAngle << Joint.PlaneMinAngle << Joint.PlaneMaxAngle << Joint.TwistMinAngle
       << Joint.TwistMaxAngle << Joint.Friction << Joint.unk_68;
    if (Ar.GetPackageVer() >= 24)
        Ar << Joint.unk_6c << Joint.unk_70 << Joint.unk_74 << Joint.unk_78 << Joint.unk_7c << Joint.unk_80;
    else {
        Joint.unk_6c = 7500.f;
        Joint.unk_70 = 100000.f;
        Joint.unk_74 = 7500.f;
        Joint.unk_78 = 100000.f;
        Joint.unk_7c = 1.f;
        Joint.unk_80 = 1.f;
    }
    if (Ar.GetPackageVer() >= 36)
        Ar << Joint.unk_84;
    else
        Joint.unk_84 = 0;
    return Ar;
}

// operator<<: two numbers. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FNumberPair &Pair)
{
    return Ar << Pair.A << Pair.B;
}

// operator<<: two numbers of another kind. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FNumberPair2 &Pair)
{
    return Ar << Pair.A << Pair.B;
}

// operator<<: two numbers of a third kind. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FNumberPair3 &Pair)
{
    return Ar << Pair.A << Pair.B;
}

// operator<<: a number and a point. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FNumberedPoint &Item)
{
    return Ar << Item.Number << Item.Point;
}

// operator<<: a number and a point of another kind. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FNumberedPoint2 &Item)
{
    return Ar << Item.Number << Item.Point;
}

// operator<<: four numbers. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FFourNumbers &Item)
{
    return Ar << Item.A << Item.B << Item.C << Item.D;
}

// operator<<: a name with three numbers. Packages before the versions 92 and 93 hold fewer of them. The name of the
// record is invented.
FArchive &operator<<(FArchive &Ar, FNamedAttachment &Item)
{
    if (Ar.GetPackageVer() < 92) {
        Item.unk_8 = 0;
        Item.unk_c = 0;
        return Ar << Item.Name << Item.unk_4;
    }
    if (Ar.GetPackageVer() < 93) {
        Item.unk_8 = 0;
        Item.unk_c = 0;
        return Ar << Item.Name << Item.unk_4 << Item.unk_8;
    }
    return Ar << Item.Name << Item.unk_4 << Item.unk_8 << Item.unk_c;
}

// operator<<: the place of a bone at its parent. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FJointPlace &Place)
{
    return Ar << Place.Orientation << Place.Position << Place.Length << Place.XSize << Place.YSize << Place.ZSize;
}

// operator<<: eight short numbers. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FEightWords &Item)
{
    return Ar << Item.A << Item.B << Item.C << Item.D << Item.E << Item.F << Item.G << Item.H;
}

// operator<<: a bone of the reference skeleton. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FSkeletonBone &Bone)
{
    return Ar << Bone.Name << Bone.Flags << Bone.Place << Bone.NumChildren << Bone.ParentIndex;
}

// operator<<: a name and two numbers. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FNamedRange &Item)
{
    return Ar << Item.Name << Item.First << Item.Count;
}

// operator<<: two short numbers. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FWordPair &Pair)
{
    return Ar << Pair.A << Pair.B;
}

// operator<<: a name with a place and a turn. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FNamedPlace &Place)
{
    return Ar << Place.Name << Place.Position << Place.Orientation;
}

// operator<<: a kind and a vector. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FTypedVector &Item)
{
    return Ar << Item.Type << Item.Vector;
}

// operator<<: a kind and a vector of another list. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FTypedVector2 &Item)
{
    return Ar << Item.Type << Item.Vector;
}

// operator<<: a body of a ragdoll. Newer packages hold more of it. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FRagdollBody &Body)
{
    Ar << Body.unk_0 << Body.unk_4 << Body.unk_8 << Body.unk_c << Body.unk_10 << Body.unk_1c << Body.unk_28 << Body.unk_2c;
    if (Ar.GetPackageVer() >= 53)
        Ar << Body.unk_30 << Body.unk_34;
    else {
        Body.unk_30 = 0;
        Body.unk_34 = 0;
    }
    if (Ar.GetPackageVer() >= 54)
        Ar << Body.unk_38;
    else
        Body.unk_38 = 0;
    if (Ar.GetPackageVer() >= 79)
        Ar << Body.unk_3c;
    else
        Body.unk_3c = 0;
    if (Ar.GetPackageVer() >= 55)
        Ar << Body.unk_40 << Body.unk_44;
    else {
        Body.unk_40 = 0;
        Body.unk_44 = 0;
    }
    if (Ar.GetPackageVer() >= 56)
        Ar << Body.unk_48;
    else
        Body.unk_48 = 0;
    return Ar;
}

// operator<<: a shape that hangs on a bone. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FBoneShape &Shape)
{
    return Ar << Shape.unk_0 << Shape.unk_4 << Shape.unk_8 << Shape.unk_c << Shape.unk_18 << Shape.unk_1c << Shape.unk_20
              << Shape.unk_2c << Shape.unk_38 << Shape.unk_44;
}

// operator<<: the saved numbers of a record of twelve. The name of the record is invented.
FArchive &operator<<(FArchive &Ar, FPartlySaved &Item)
{
    return Ar << Item.unk_0 << Item.unk_4 << Item.unk_8 << Item.unk_c << Item.unk_20 << Item.unk_24 << Item.unk_28 << Item.unk_2c;
}
