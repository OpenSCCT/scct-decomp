// root_transport.h -- the transport layer of the current context, from RootTransport.cpp
#ifndef CAMPAIGN_QUAZAL_ROOT_TRANSPORT_H
#define CAMPAIGN_QUAZAL_ROOT_TRANSPORT_H

#include "instance_table.h"
#include "root_object.h"

namespace Quazal {

// What sends and receives packets. The names are invented.
class Transport : public RootObject {
public:
    virtual ~Transport();                                                               // slot 0
    virtual void unk_slot_1();
    virtual void unk_slot_2();
    virtual void unk_slot_3();
    virtual void unk_slot_4();
    virtual bool Open(unsigned short port, unsigned short *openedPort, bool isServer, int unread) = 0;  // slot 5
    virtual bool Close(unsigned short port) = 0;                                        // slot 6

    // GetMaximumPacketSize -- how many bytes one packet may have. The name is invented.
    unsigned int GetMaximumPacketSize() const { return m_maximumPacketSize; }

private:
    unsigned int unk_04;            // +0x04
    unsigned int m_maximumPacketSize;           // +0x08
};

// RootTransport.cpp names the class. The members' names are invented.
class RootTransport : public RootObject {
public:
    static RootTransport *GetInstance()
    {
        InstanceControl *control = InstanceTable::GetControl(InstanceControl::INDEX_ROOT_TRANSPORT);
        if (control == 0) {
            return 0;
        }
        return (RootTransport *)control->GetInstance();
    }

    // GetTransport -- the transport of the current context, or 0. The name is invented.
    static Transport *GetTransport()
    {
        RootTransport *root = GetInstance();
        if (root == 0) {
            return 0;
        }
        return root->m_pTransport;
    }

    static unsigned short GetWellKnownPort();                                           // 0x49ac30

private:
    unsigned int unk_00[13];        // +0x00
    Transport *m_pTransport;        // +0x34
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_ROOT_TRANSPORT_H
