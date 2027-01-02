// mopp_settings.cpp -- hkMoppSettings, how closely a tree of boxes fits and what it may cost
//
// The names are invented.
#include "mopp_builder.h"

// The settings a mesh of the world gets.
hkMoppSettings::hkMoppSettings()
{
    unk_28 = 0.3f;
    unk_20 = 0.4f;
    unk_24 = 0.1f;
    m_tolerance.set(0.05f, 0.05f, 0.05f, 0.0f);
    m_keepsIdsTogether = true;
    m_isSlow = true;
}

// Sets how far a box may lie outside of a shape.
void hkMoppSettings::setTolerance(const hkVector4& tolerance)
{
    m_tolerance = tolerance;
}

// Returns how far a box may lie outside of a shape.
hkVector4 hkMoppSettings::getTolerance() const
{
    return m_tolerance;
}

// Gives each kind of cost the same weight. There is only one level.
hkMoppCostSettings::hkMoppCostSettings(int level)
{
    m_overlap = 1.0f;
    m_width = 1.0f;
    m_numbers = 1.0f;
    m_balance = 1.0f;
    m_ids = 1.0f;
    m_maxSize = 0.5f;
}

// A function of hkMoppAssemblerSettings that assigns.
typedef hkMoppAssemblerSettings& (hkMoppAssemblerSettings::*hkMoppAssign)(const hkMoppAssemblerSettings&);

// Makes the compiler give out the assignment of hkMoppAssemblerSettings. This function is not part of the image.
hkMoppAssign hkKeepMoppAssignment()
{
    return &hkMoppAssemblerSettings::operator=;
}

#pragma inline_depth(0)
// Makes the compiler give out the constructor of hkMoppAssemblerSettings. This function is not part of the image.
void hkKeepMoppSettings()
{
    hkMoppAssemblerSettings settings;
}
#pragma inline_depth()
