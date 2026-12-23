// ladder_drop_results.cpp -- forgetting the answer to a question about the ladder

#include "services.h"

// ServiceClient::DropResults
void ServiceClient::DropResults( unsigned int RequestId )
{
    Results.Erase( RequestId );
}
