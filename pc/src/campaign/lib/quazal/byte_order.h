// byte_order.h -- numbers in network byte order for the Quazal Net-Z library
#ifndef CAMPAIGN_QUAZAL_BYTE_ORDER_H
#define CAMPAIGN_QUAZAL_BYTE_ORDER_H

namespace Quazal {

extern bool g_bSwapByteOrder;       // 0x1131b150: numbers travel with the high byte first. The name is invented.

// From the network to the machine and back. The names are invented.
void ReadSwapped2(const void *source, void *number);        // 0x498070
void ReadSwapped4(const void *source, void *number);        // 0x498090
void ReadSwapped8(const void *source, void *number);        // 0x4980c0
void WriteSwapped2(const void *number, void *target);       // 0x498150
void WriteSwapped4(const void *number, void *target);       // 0x498170
void WriteSwapped8(const void *number, void *target);       // 0x498190

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_BYTE_ORDER_H
