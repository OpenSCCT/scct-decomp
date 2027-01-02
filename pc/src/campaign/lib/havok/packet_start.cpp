// packet_start.cpp -- how a piece of a file with a name starts
//
// The names are invented.
#include "hk_array.h"
#include "hk_serializable.h"
#include "text_string.h"

// The kind of a packet. The compiler stores it after the table of the packet, as it does for a member with a
// constructor of its own.
class hkPacketKind {
public:
    enum Kind { DATA = 1, OBJECT = 2 };

    hkPacketKind(Kind kind) : m_kind(kind) {}

    int m_kind;
};

// VIEW: part of hkPacket, to be joined with object_packet.h. The table is at 0x1114a124.
class hkPacket : public hkCountedObject {
public:
    hkPacket(hkPacketKind::Kind kind, const hkString& name);

    hkPacketKind m_kind;
    hkString m_name;
};

// Makes a packet of a kind with a name.
hkPacket::hkPacket(hkPacketKind::Kind kind, const hkString& name) : m_kind(kind), m_name(name)
{
}
