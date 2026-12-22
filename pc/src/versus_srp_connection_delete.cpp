// versus_srp_connection_delete.cpp -- the destructor of a ubi.com reliable connection

#include "versus_srp_endpoint.h"

// SrpConnection::~SrpConnection
SrpConnection::~SrpConnection()
{
    Close();
}
