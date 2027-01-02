// message_sink.h -- takes over how messages reach a set of stations
#ifndef CAMPAIGN_QUAZAL_MESSAGE_SINK_H
#define CAMPAIGN_QUAZAL_MESSAGE_SINK_H

#include "pseudo_global_variable.h"

namespace Quazal {

class DuplicatedObject;
class Message;
class SelectionIterator;

// The program can replace the way that messages are sent. The names are invented.
class MessageSink : public RootObject {
public:
    virtual ~MessageSink();                                                             // slot 0
    // slot 1
    virtual void Send(Message *message, SelectionIterator *stations, DuplicatedObject *object, unsigned int flags) = 0;
    virtual void OnJoined(Message *message);                                            // slot 2: guess, from 0x4a7d90

    static MessageSink *GetInstance() { return s_pInstance.Get(); }

private:
    static PseudoGlobalVariable<MessageSink *> s_pInstance;     // 0x1131b1e0
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_MESSAGE_SINK_H
