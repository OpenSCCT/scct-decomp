// action_descriptions.cpp -- what the library knows about its action classes
//
// Each class hands five functions and a list of members to its description. The names of the
// members are the library's.
#include "../cinfo_functions.h"
#include "angular_dashpot_action.h"
#include "dashpot_action.h"
#include "motor_action.h"
#include "spring_action.h"

// Constructor.
hkSpringAction::Cinfo::Cinfo()
{
    m_pivotA.setZero();
    m_pivotB.setZero();
    m_restLength = 1.0f;
    m_strength = 1000.0f;
    m_damping = 0.1f;
    m_onCompression = true;
    m_onExtension = true;
}

// Constructor.
hkDashpotAction::Cinfo::Cinfo()
{
    m_pivotA.setZero();
    m_pivotB.setZero();
    m_strength = 0.1f;
    m_damping = 0.01f;
}

// Constructor.
hkAngularDashpotAction::Cinfo::Cinfo()
{
    m_rotation.setIdentity();
    m_strength = 0.1f;
    m_damping = 0.01f;
}

template struct hkCinfoFunctionsOf<hkSpringAction>;
template struct hkCinfoFunctionsOf<hkDashpotAction>;
template struct hkCinfoFunctionsOf<hkAngularDashpotAction>;
