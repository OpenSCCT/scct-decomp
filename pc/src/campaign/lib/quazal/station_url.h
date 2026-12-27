// station_url.h -- the address of a station with its parameters
#ifndef CAMPAIGN_QUAZAL_STATION_URL_H
#define CAMPAIGN_QUAZAL_STATION_URL_H

#include "list.h"
#include "message.h"
#include "root_object.h"

namespace Quazal {

// StationURL.cpp names the class. The members' names are invented.
class StationURL : public RootObject {
public:
    StationURL();                                                                       // 0x492680
    StationURL(const wchar_t *text);                                                    // 0x4914e0
    ~StationURL();                                                                      // 0x491520

    const wchar_t *GetText();                                                           // 0x490e60

private:
    unsigned int unk_0;             // +0x00
    unsigned int unk_4;             // +0x04
};

Message &operator<<(Message &message, StationURL &url);                                 // 0x4a4610

Message &operator>>(Message &message, List<StationURL> &urls);                          // 0x4b01a0

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_STATION_URL_H
