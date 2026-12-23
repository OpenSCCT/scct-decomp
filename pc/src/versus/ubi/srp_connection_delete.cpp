// srp_connection_delete.cpp -- the destructor of a ubi.com reliable connection

#include "srp_endpoint.h"

// SrpConnection::~SrpConnection
SrpConnection::~SrpConnection()
{
    Close();
}
