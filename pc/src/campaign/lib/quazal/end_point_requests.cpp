// end_point_requests.cpp -- opens and closes the connection to another station
#include "station_address.h"

namespace Quazal {

// VIEW: members of EndPoint, to be joined with end_point.h and station_address.h. The names are invented.
class EndPointRequests : public EndPoint {
public:
    Result BeginConnect(Buffer *data, Buffer *answer, Callback callback, const CallbackData &callbackData,
        unsigned int milliseconds);                                                     // 0x4b9eb0
    Result BeginDisconnect(Callback callback, const CallbackData &callbackData, unsigned int milliseconds);
                                                                                        // 0x4d9f70
};

// EndPointRequests::BeginConnect -- passes the request on to the kind of connection. The name is invented.
Result EndPointRequests::BeginConnect(Buffer *data, Buffer *answer, Callback callback, const CallbackData &callbackData,
    unsigned int milliseconds)
{
    return Connect(data, answer, callback, callbackData, milliseconds);
}

// EndPointRequests::BeginDisconnect -- passes the request on to the kind of connection. The name is invented.
Result EndPointRequests::BeginDisconnect(Callback callback, const CallbackData &callbackData, unsigned int milliseconds)
{
    return Disconnect(callback, callbackData, milliseconds);
}

} // namespace Quazal
