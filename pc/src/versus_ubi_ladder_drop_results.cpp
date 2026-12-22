// versus_ubi_ladder_drop_results.cpp -- forgetting the answer to a question about the ladder

#include "versus_ubi_pointer_map.h"

class CConnection;
class ServiceProxy;
class CProxyHandler;
class CMsgQueue;
class CCurMessage;
class clPersistentCB;
class clLadderQueryCB;
class CLadderRequest;
class CLadderResults;

// LadderClient: the questions about the ladders. It follows versus_ubi_service_client.h, whose map
// takes the key by reference; the slot this function calls (0x264400) takes it by value. Only the
// members up to the map are declared.
class LadderClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    void DropResults( unsigned int RequestId );

    CConnection* Router;
    ServiceProxy* Proxy;
    CProxyHandler* Handler;
    CMsgQueue* Messages;
    CCurMessage* Message;
    clPersistentCB* PersistentCallbacks;
    bool bUserPersistentCallbacks;
    clLadderQueryCB* LadderCallbacks;
    bool bUserLadderCallbacks;
    int LastRequestId;
    CLadderRequest* Request;
    clPointerMap<unsigned int, CLadderResults*> Results;
};

// LadderClient::DropResults
void LadderClient::DropResults( unsigned int RequestId )
{
    Results.EraseKey( RequestId );
}
