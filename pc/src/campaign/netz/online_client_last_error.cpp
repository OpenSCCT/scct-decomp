// online_client_last_error.cpp -- the last error of the online client
//
// The names are invented.
#include "online_client.h"

// COnlineClient::SetError: keeps what went wrong until the menus ask. The last argument is not used.
void COnlineClient::SetError(INT Source, INT Code, UBOOL bUnused)
{
    LastError.Source = Source;
    LastError.Code = Code;
    bError = true;
}

// COnlineClient::GetLastError: whether something went wrong, and what.
bool COnlineClient::GetLastError(FOnlineError *Error)
{
    *Error = LastError;
    return bError;
}
