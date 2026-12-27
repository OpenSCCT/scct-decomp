// end_point.h -- the other end of a connection of the transport layer
#ifndef CAMPAIGN_QUAZAL_END_POINT_H
#define CAMPAIGN_QUAZAL_END_POINT_H

#include "buffer.h"
#include "do_handle.h"
#include "message.h"

namespace Quazal {

class StationURL;

// What stands for another station in the transport layer. The names are invented.
class EndPoint : public MessageSource {
public:
    // What the owner of a callback gets back.
    struct CallbackData {
        CallbackData(void *pointer) : m_pointer(pointer) {}

        void *m_pointer;
    };
    typedef void (*ConnectCallback)(EndPoint *endPoint, Result result, CallbackData &data);

    virtual void unk_slot_1();
    virtual void unk_slot_2();
    virtual void unk_slot_3();
    virtual bool HasFailed();                                               // slot 4: guess, from 0x47edc0
    virtual bool IsConnected();                                             // slot 5: guess, from 0x47ee40
    virtual bool IsOpen();                                                  // slot 6: guess, from 0x4d9280
    virtual void unk_slot_7();
    virtual void unk_slot_8();
    virtual void unk_slot_9();
    virtual void unk_slot_10();
    virtual void unk_slot_11();
    virtual void unk_slot_12();
    virtual void Trace(unsigned int kinds);                                 // slot 13: guess, from 0x4d9010
    virtual void unk_slot_14();
    virtual void unk_slot_15();
    virtual StationURL *GetURL();                                           // slot 16: guess, from 0x4d9890
    virtual int GetRoundTripTime();                                         // slot 17: guess, from 0x47f1c0
    virtual int GetLossRate();                                              // slot 18: guess, from 0x47f240
    // Connect -- opens the connection; the callback hears the result.
    virtual Result Connect(Buffer *data, unsigned int flags, ConnectCallback callback, const CallbackData &callbackData,
        unsigned int milliseconds);                                         // slot 19: guess, from 0x4d96e0
    virtual void unk_slot_20();
    virtual Result DoSend(Buffer *packet, unsigned int flags);              // slot 21

    Result Send(Buffer *packet, unsigned int flags) { return DoSend(packet, flags); }   // 0x4a7470
    DOHandle GetStation() const { return m_station; }
    unsigned int GetUser() const { return m_user; }
    void SetStation(DOHandle station) { m_station = station; }

    void AddUse();                                                          // 0x4d2770: invented name
    void RemoveUse();                                                       // 0x4d2780: invented name

private:
    unsigned int unk_04[4];         // +0x04
    DOHandle m_station;             // +0x14
    unsigned int m_user;            // +0x18: guess
    unsigned int m_useCount;        // +0x1c
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_END_POINT_H
