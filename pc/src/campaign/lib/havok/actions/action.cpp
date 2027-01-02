// action.cpp -- hkAction, the base of objects that push bodies in every step
//
// The class name is in the library's class table (0x1131bc70). The names of the functions are invented.
#include "action.h"

// Takes the values that may change.
void hkAction::updateFromCinfo(const Cinfo& cinfo)
{
    m_userData = cinfo.m_userData;
}

// Copies what the action is made of.
void hkAction::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_userData = m_userData;
}

// Constructor.
hkAction::hkAction(const Cinfo& cinfo)
{
    m_userData = cinfo.m_userData;
}
