// rdsound3d_algorithm.cpp -- the choice of the algorithm for sounds in space

#include "rdsound3d.h"

static GUID G3DAlgorithm = { 0 };

// RDSound3D::Get3DAlgorithm
GUID RDSound3D::Get3DAlgorithm()
{
    return G3DAlgorithm;
}

// RDSound3D::SetSoftwareOnly
void RDSound3D::SetSoftwareOnly(int software)
{
    software_only = software;
}

// RDSound3D::IsSoftwareOnly
int RDSound3D::IsSoftwareOnly()
{
    return software_only;
}

// RDSound3D::Set3DAlgorithm
void RDSound3D::Set3DAlgorithm(int quality)
{
    switch (quality) {
    case 0:
        G3DAlgorithm = DS3DALG_HRTF_FULL;
        break;
    case 1:
        G3DAlgorithm = DS3DALG_HRTF_LIGHT;
        break;
    case 2:
        G3DAlgorithm = DS3DALG_NO_VIRTUALIZATION;
        break;
    }
}
