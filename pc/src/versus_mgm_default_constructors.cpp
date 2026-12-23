// versus_mgm_default_constructors.cpp -- two Magma objects whose construction sets only a vtable

#include "versus_mgm_factory.h"

// MgmSoundAction::MgmSoundAction: leaves the sound for the reader to set.
MgmSoundAction::MgmSoundAction()
{
}

// MgmReaderFactory::MgmReaderFactory
MgmReaderFactory::MgmReaderFactory()
{
}
