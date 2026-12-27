// client_protocol.cpp -- the side of a protocol that makes the calls
#include "protocol.h"

namespace Quazal {

// ClientProtocol::CallLocally -- calls the server of this program. The name is invented.
bool ClientProtocol::CallLocally(CallContext *context, Message *message)
{
    unsigned char partnerId = ProtocolRequestBroker::GetPartnerId(GetId());
    Protocol *server = GetBroker()->Find(partnerId);
    if (server == 0) {
        context->SetState(CallContext::CallFailure, Result(RESULT_FAILURE), false);
        return false;
    }
    Message request(message->GetBuffer());
    unsigned char id;
    request >> id;
    if (!server->GetBroker()->Call(&request, this, (ServerProtocol *)server, 0)) {
        if (context->GetState() == CallContext::CallInProgress) {
            context->SetState(CallContext::CallFailure);
        }
        return false;
    }
    return true;
}

// ClientProtocol::ReceiveResponse -- hands the answer to the call that waits for it. The name is invented.
void ClientProtocol::ReceiveResponse(Message *message, EndPoint *endPoint)
{
    LogStatus(0);
    SetIncomingEndPoint(endPoint);
    Result result;
    ExtractResult(message, &result);
    CallContext *context = FindCall(message);
    if (context != 0) {
        if (!result) {
            context->SetState(CallContext::CallFailure, result, true);
            return;
        }
        ExtractResults(message, context);
        context->SetState(CallContext::CallSuccess, Result(RESULT_SUCCESS), true);
    }
}

// ClientProtocol::SendRequest -- sends a call or makes it here. The name is invented.
bool ClientProtocol::SendRequest(CallContext *context, Message *message)
{
    if (context == 0) {
        context->SetState(CallContext::CallFailure, Result(RESULT_FAILURE), false);
        return false;
    }
    if (m_pBroker == 0) {
        context->SetState(CallContext::CallFailure);
        return false;
    }
    if (m_bLocal) {
        return CallLocally(context, message);
    }
    if (GetOutgoingEndPoint() == 0) {
        context->SetState(CallContext::CallFailure);
        return false;
    }
    if (GetOutgoingEndPoint()->Send(message->GetBuffer(), 1) == false) {
        context->SetState(CallContext::CallFailure);
        return false;
    } else {
        context->SetTargetStation(GetOutgoingEndPoint()->GetStation().GetValue());
        return true;
    }
}

} // namespace Quazal
