// mesh_archive_operators.cpp -- how the parts of an instance of a mesh are saved
#include "skeletal_mesh.h"

// operator<<(FCoords): a coordinate system
FArchive &operator<<(FArchive &Ar, FCoords &Coords)
{
    return Ar << Coords.Origin << Coords.XAxis << Coords.YAxis << Coords.ZAxis;
}

// operator<<(FBoneControl): what a script asks of one bone
FArchive &operator<<(FArchive &Ar, FBoneControl &Control)
{
    return Ar << Control.BoneIndex << Control.bTranslationFading << Control.bRotationFading << Control.Space << Control.BoneName
              << Control.Turn << Control.Trans << Control.RotationAlpha << Control.TranslationAlpha << Control.RotationFadeIn
              << Control.TranslationFadeIn << Control.RotationFadeOut << Control.TranslationFadeOut << Control.LockedCoords
              << Control.LockedMeshCoords;
}

// operator<<(FBoneScaler): the scale of one bone
FArchive &operator<<(FArchive &Ar, FBoneScaler &Scaler)
{
    return Ar << Scaler.Bone << Scaler.BoneName << Scaler.ScaleUniform << Scaler.Coords;
}
