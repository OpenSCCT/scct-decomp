// versus_d3d_modifier_info_link.cpp -- the called copy of the constructor of FModifierInfo, linked in
// as context
//
// Never a unit of its own.

#include "versus_d3d_setup_classes.h"

// FAKEMATCH: the original is the constructor of FModifierInfo, 0x6cd70. The noinline keeps the call.
__declspec(noinline) FModifierInfoCalled::FModifierInfoCalled()
{
}
