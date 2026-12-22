// versus_sr_protocol_abort_closed.cpp -- breaking off a reliable connection that is not open

#include "versus_sr_protocol.h"

// SRProtocol::AbortClosed: the handler Reset installs. The name is invented.
void SRProtocol::AbortClosed()
{
    Reset();
}
