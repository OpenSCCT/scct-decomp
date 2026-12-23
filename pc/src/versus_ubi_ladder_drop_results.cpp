// versus_ubi_ladder_drop_results.cpp -- forgetting the answer to a question about the ladder

#include "versus_ubi_services.h"

// ServiceClient::DropResults
void ServiceClient::DropResults( unsigned int RequestId )
{
    Results.Erase( RequestId );
}
