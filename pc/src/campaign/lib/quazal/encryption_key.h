// encryption_key.h -- a secret of some bytes for the Quazal Net-Z library's checksums and encryption
#ifndef CAMPAIGN_QUAZAL_ENCRYPTION_KEY_H
#define CAMPAIGN_QUAZAL_ENCRYPTION_KEY_H

#include "reference_counted.h"
#include "vector.h"

namespace Quazal {

// The name is invented.
class EncryptionKey : public ReferenceCounted {
public:
    EncryptionKey();                                                                        // 0x493c30
    EncryptionKey(const unsigned char *data, unsigned int size);                            // 0x493c50
    virtual ~EncryptionKey();                                                               // 0x493420
    EncryptionKey &operator=(const EncryptionKey &other);                                   // 0x493d70

    unsigned int GetSize() const;                                                           // 0x492dd0
    const unsigned char *GetData() const;                                                   // 0x493160

private:
    Vector<unsigned char> m_data;   // +0x08
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_ENCRYPTION_KEY_H
