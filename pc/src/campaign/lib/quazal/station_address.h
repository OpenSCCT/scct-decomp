// station_address.h -- the address of a station and the connection to it, at their true sizes
// The classes of station_url.h (four bytes too long) and end_point.h stay out: their guards are set here.
#ifndef CAMPAIGN_QUAZAL_STATION_ADDRESS_H
#define CAMPAIGN_QUAZAL_STATION_ADDRESS_H

#define CAMPAIGN_QUAZAL_STATION_URL_H
#define CAMPAIGN_QUAZAL_END_POINT_H

#include "buffer.h"
#include "do_handle.h"
#include "list.h"
#include "message.h"
#include "quazal_string.h"
#include "result.h"

namespace Quazal {

class Protocol;
class Transport;

// VIEW: all of StationURL, to be joined with station_url.h
// StationURL.cpp names the class. The members' names are invented.
class StationURL : public RootObject {
public:
    StationURL();                                                                       // 0x492680
    StationURL(const wchar_t *text);                                                    // 0x4914e0
    StationURL(const StationURL &other);                                                // 0x4915f0
    ~StationURL();                                                                      // 0x491520

    const wchar_t *GetText();                                                           // 0x490e60
    void Trace(unsigned int kinds);                                                     // 0x491080
    void SetText(const wchar_t *text);                                                  // 0x491210
    unsigned short GetPort();                                                           // 0x492210
    int GetType();                                                                      // 0x492270
    void SetPort(unsigned short port);                                                  // 0x4928c0
    void SetStream(int stream);                                                         // 0x492910
    void SetType(int type);                                                             // 0x492960

private:
    wchar_t *m_pText;               // +0x00
};

Message &operator<<(Message &message, StationURL &url);                                 // 0x4a4610
Message &operator>>(Message &message, StationURL &url);                                 // 0x4a4640

// ReadURLs -- reads the addresses after their number. The name is invented.
void ReadURLs(Message &message, List<StationURL> &urls);                                // 0x4b01a0

// VIEW: the whole of EndPoint, to be joined with end_point.h and message.h
// What stands for another station in the transport layer. The names are invented.
class EndPoint {
public:
    // What the owner of a callback gets back.
    struct CallbackData {
        CallbackData(void *pointer) : m_pointer(pointer) {}

        void *m_pointer;
    };
    typedef void (*Callback)(EndPoint *endPoint, Result result, CallbackData &data);

    EndPoint(Transport *transport, StationURL url);                                     // 0x4d2700

    virtual void OnUnused();                                                // slot 0: 0x4d28e0
    virtual bool IsDisconnected() = 0;                                      // slot 1
    virtual bool IsConnecting() = 0;                                        // slot 2
    virtual bool IsDisconnecting() = 0;                                     // slot 3
    virtual bool HasFailed() = 0;                                           // slot 4
    virtual bool IsConnected() = 0;                                         // slot 5
    virtual bool IsOpen() = 0;                                              // slot 6
    virtual bool IsClosed() = 0;                                            // slot 7
    virtual void Open() = 0;                                                // slot 8
    virtual void Close() = 0;                                               // slot 9
    virtual int GetState() = 0;                                             // slot 10
    virtual Result SetProtocol(Protocol *protocol);                         // slot 11: 0x4d2810
    virtual Protocol *GetProtocol();                                        // slot 12: 0x4d2860
    virtual void Trace(unsigned int kinds);                                 // slot 13: 0x4d2800
    virtual bool SetOption(int option, unsigned int value) = 0;             // slot 14
    virtual unsigned int GetOption(int option) = 0;                         // slot 15
    virtual StationURL *GetURL();                                           // slot 16: 0x4d2750
    virtual int GetRoundTripTime() = 0;                                     // slot 17
    virtual int GetLossRate() = 0;                                          // slot 18
    // Connect, Disconnect -- the callback hears the result.
    virtual Result Connect(Buffer *data, Buffer *answer, Callback callback, const CallbackData &callbackData,
        unsigned int milliseconds) = 0;                                     // slot 19
    virtual Result Disconnect(Callback callback, const CallbackData &callbackData, unsigned int milliseconds) = 0;  // slot 20
    virtual Result DoSend(Buffer *packet, unsigned int flags) = 0;          // slot 21

    void AddReference();                                                                // 0x4d2770
    void ReleaseReference();                                                            // 0x4d28f0

    void SetContext(unsigned int context) { m_context = context; }

protected:
    Transport *m_pTransport;        // +0x04
    StationURL m_url;               // +0x08
    Protocol *m_pProtocol;          // +0x0c
    unsigned int unk_10;            // +0x10
    unsigned int m_context;         // +0x14: guess
    unsigned int unk_18;            // +0x18
    unsigned int m_useCount;        // +0x1c
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_STATION_ADDRESS_H
