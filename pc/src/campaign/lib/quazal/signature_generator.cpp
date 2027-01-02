// signature_generator.cpp -- makes the secret number that a station has to put into its packets
#include "bit_stream_class.h"
#include "checksum_algorithm.h"
#include "clock.h"

namespace Quazal {

// An object that goes away with the pointer. The names are invented.
template<class T>
class OwnedPointer {
public:
    OwnedPointer() : m_pObject(0) {}
    ~OwnedPointer() { delete m_pObject; }                                                   // 0x4e9140

    OwnedPointer &operator=(T *object)                                                      // 0x4e9150
    {
        delete m_pObject;
        m_pObject = object;
        return *this;
    }
    T *operator->() const { return m_pObject; }

private:
    T *m_pObject;                   // +0x00
};

// TransportSignatureGenerator.cpp names the class. The names of its members are invented.
class TransportSignatureGenerator {
public:
    TransportSignatureGenerator();                                                          // 0x4e9190
    ~TransportSignatureGenerator();                                                         // 0x4e92f0

    unsigned int Generate(unsigned int address, unsigned short port);                       // 0x4e9300

private:
    OwnedPointer<KeyedChecksumAlgorithm> m_algorithm;       // +0x00
};

// TransportSignatureGenerator::TransportSignatureGenerator -- makes a key from the time.
TransportSignatureGenerator::TransportSignatureGenerator()
{
    m_algorithm = new (L"TransportSignatureGenerator.cpp", 0x14) KeyedMD5Checksum;
    Time start = Clock::GetNow();
    Buffer seed(0x400);
    BitStream stream(&seed);
    stream << (unsigned __int64)Clock::GetNow();
    Buffer digest(0x400);
    m_algorithm->Compute(&seed, &digest);
    EncryptionKey key(digest.GetData(), digest.GetSize());
    m_algorithm->SetKey(key);
}

// TransportSignatureGenerator::~TransportSignatureGenerator -- the algorithm goes with its pointer.
TransportSignatureGenerator::~TransportSignatureGenerator()
{
}

// TransportSignatureGenerator::Generate -- the same number for the same address and port. The name is invented.
unsigned int TransportSignatureGenerator::Generate(unsigned int address, unsigned short port)
{
    Buffer data(0x400);
    BitStream stream(&data);
    stream << address;
    stream << port;
    Buffer digest(0x400);
    m_algorithm->Compute(&data, &digest);
    BitStream digestStream(&digest);
    unsigned int signature;
    digestStream >> signature;
    return signature;
}

} // namespace Quazal
