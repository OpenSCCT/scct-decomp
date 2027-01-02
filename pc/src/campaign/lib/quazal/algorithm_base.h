// algorithm_base.h -- what the checksum and encryption algorithms of the Quazal Net-Z library have in common
#ifndef CAMPAIGN_QUAZAL_ALGORITHM_BASE_H
#define CAMPAIGN_QUAZAL_ALGORITHM_BASE_H

#include "root_object.h"

namespace Quazal {

// The algorithms and the compression of the transports derive from it. The name is invented.
class AlgorithmBase : public RootObject {
public:
    AlgorithmBase() : unk_04(0) {}
    virtual ~AlgorithmBase() {}     // slot 0: 0x4cd900

private:
    unsigned int unk_04;            // +0x04
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_ALGORITHM_BASE_H
