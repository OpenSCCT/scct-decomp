// md5_digest.cpp -- the MD5 digest of the Quazal Net-Z library, after the published algorithm (RFC 1321)
#include "md5_digest.h"

#include "log.h"

namespace {

// The byte 0x80 and zeros, which fill up the last block. 0x111cdd20
unsigned char s_padding[64] = { 0x80 };

} // namespace

// MD5::Init -- the state before the first byte. The name follows RFC 1321.
inline void MD5::Init()
{
    m_bFinalized = false;
    m_count[0] = 0;
    m_count[1] = 0;
    m_state[0] = 0x67452301;
    m_state[1] = 0xefcdab89;
    m_state[2] = 0x98badcfe;
    m_state[3] = 0x10325476;
}

// MD5::Encode -- writes words as bytes, the lowest first. The name follows RFC 1321.
inline void MD5::Encode(unsigned char *output, const unsigned int *input, unsigned int length)
{
    for (unsigned int i = 0, j = 0; j < length; i++, j += 4) {
        output[j] = (unsigned char)(input[i] & 0xff);
        output[j + 1] = (unsigned char)((input[i] >> 8) & 0xff);
        output[j + 2] = (unsigned char)((input[i] >> 16) & 0xff);
        output[j + 3] = (unsigned char)((input[i] >> 24) & 0xff);
    }
}

// MD5::Decode -- reads words from bytes, the lowest first. The name follows RFC 1321.
inline void MD5::Decode(unsigned int *output, const unsigned char *input, unsigned int length)
{
    for (unsigned int i = 0, j = 0; j < length; i++, j += 4) {
        output[i] = (unsigned int)input[j] | ((unsigned int)input[j + 1] << 8) | ((unsigned int)input[j + 2] << 16)
            | ((unsigned int)input[j + 3] << 24);
    }
}

// MD5::Copy -- copies bytes one by one. The name is invented.
inline void MD5::Copy(unsigned char *output, const unsigned char *input, unsigned int length)
{
    for (unsigned int i = 0; i < length; i++) {
        output[i] = input[i];
    }
}

// MD5::Fill -- sets bytes one by one. The name is invented.
inline void MD5::Fill(unsigned char *output, unsigned char value, unsigned int length)
{
    for (unsigned int i = 0; i < length; i++) {
        output[i] = value;
    }
}

// MD5::RotateLeft -- what leaves the word on the left comes back on the right. The name is invented.
inline unsigned int MD5::RotateLeft(unsigned int value, unsigned int shift)
{
    return (value << shift) | (value >> (32 - shift));
}

// MD5::F -- the first of the four ways to mix three words. The name follows RFC 1321.
inline unsigned int MD5::F(unsigned int x, unsigned int y, unsigned int z)
{
    return (x & y) | (~x & z);
}

// MD5::G -- the second way to mix three words. The name follows RFC 1321.
inline unsigned int MD5::G(unsigned int x, unsigned int y, unsigned int z)
{
    return (x & z) | (y & ~z);
}

// MD5::H -- the third way to mix three words. The name follows RFC 1321.
inline unsigned int MD5::H(unsigned int x, unsigned int y, unsigned int z)
{
    return x ^ y ^ z;
}

// MD5::I -- the fourth way to mix three words. The name follows RFC 1321.
inline unsigned int MD5::I(unsigned int x, unsigned int y, unsigned int z)
{
    return y ^ (x | ~z);
}

// MD5::StepF -- one step of the first round. The name is invented.
inline void MD5::StepF(unsigned int &a, unsigned int b, unsigned int c, unsigned int d, unsigned int word,
    unsigned int shift, unsigned int constant)
{
    a += F(b, c, d) + word + constant;
    a = RotateLeft(a, shift) + b;
}

// MD5::StepG -- one step of the second round. The name is invented.
inline void MD5::StepG(unsigned int &a, unsigned int b, unsigned int c, unsigned int d, unsigned int word,
    unsigned int shift, unsigned int constant)
{
    a += G(b, c, d) + word + constant;
    a = RotateLeft(a, shift) + b;
}

// MD5::StepH -- one step of the third round. The name is invented.
inline void MD5::StepH(unsigned int &a, unsigned int b, unsigned int c, unsigned int d, unsigned int word,
    unsigned int shift, unsigned int constant)
{
    a += H(b, c, d) + word + constant;
    a = RotateLeft(a, shift) + b;
}

// MD5::StepI -- one step of the fourth round. The name is invented.
inline void MD5::StepI(unsigned int &a, unsigned int b, unsigned int c, unsigned int d, unsigned int word,
    unsigned int shift, unsigned int constant)
{
    a += I(b, c, d) + word + constant;
    a = RotateLeft(a, shift) + b;
}

// MD5::MD5 -- a digest of nothing yet.
MD5::MD5()
{
    Init();
}

// MD5::raw_digest -- a copy of the 16 bytes, which the caller deletes. A text gives the name.
unsigned char *MD5::raw_digest()
{
    unsigned char *digest = new unsigned char[DIGEST_SIZE];
    if (!m_bFinalized) {
        Quazal::Log::Printf(Quazal::LOG_CRITICAL,
            L"MD5::raw_digest:  Can't get digest if you haven't finalized the digest!");
        return (unsigned char *)"";
    }
    Copy(digest, m_digest, DIGEST_SIZE);
    return digest;
}

// MD5::hex_digest -- the digest as 32 digits, which the caller releases. A text gives the name.
char *MD5::hex_digest()
{
    char *text = Quazal::AllocateArray<char>(2 * DIGEST_SIZE + 1, L"MD5.cpp", 0xdb);
    if (!m_bFinalized) {
        Quazal::Log::Printf(Quazal::LOG_CRITICAL,
            L"MD5::hex_digest:  Can't get digest if you haven't finalized the digest!");
        return "";
    }
    for (int i = 0; i < DIGEST_SIZE; i++) {
        sprintf(text + i * 2, "%02x", m_digest[i]);
    }
    text[2 * DIGEST_SIZE] = 0;
    return text;
}

// MD5::Transform -- takes a block of 64 bytes into the state. The name follows RFC 1321.
void MD5::Transform(const unsigned char *block)
{
    unsigned int a = m_state[0];
    unsigned int b = m_state[1];
    unsigned int c = m_state[2];
    unsigned int d = m_state[3];
    unsigned int words[16];
    Decode(words, block, 64);

    // Round 1
    StepF(a, b, c, d, words[0], 7, 0xd76aa478);
    StepF(d, a, b, c, words[1], 12, 0xe8c7b756);
    StepF(c, d, a, b, words[2], 17, 0x242070db);
    StepF(b, c, d, a, words[3], 22, 0xc1bdceee);
    StepF(a, b, c, d, words[4], 7, 0xf57c0faf);
    StepF(d, a, b, c, words[5], 12, 0x4787c62a);
    StepF(c, d, a, b, words[6], 17, 0xa8304613);
    StepF(b, c, d, a, words[7], 22, 0xfd469501);
    StepF(a, b, c, d, words[8], 7, 0x698098d8);
    StepF(d, a, b, c, words[9], 12, 0x8b44f7af);
    StepF(c, d, a, b, words[10], 17, 0xffff5bb1);
    StepF(b, c, d, a, words[11], 22, 0x895cd7be);
    StepF(a, b, c, d, words[12], 7, 0x6b901122);
    StepF(d, a, b, c, words[13], 12, 0xfd987193);
    StepF(c, d, a, b, words[14], 17, 0xa679438e);
    StepF(b, c, d, a, words[15], 22, 0x49b40821);

    // Round 2
    StepG(a, b, c, d, words[1], 5, 0xf61e2562);
    StepG(d, a, b, c, words[6], 9, 0xc040b340);
    StepG(c, d, a, b, words[11], 14, 0x265e5a51);
    StepG(b, c, d, a, words[0], 20, 0xe9b6c7aa);
    StepG(a, b, c, d, words[5], 5, 0xd62f105d);
    StepG(d, a, b, c, words[10], 9, 0x02441453);
    StepG(c, d, a, b, words[15], 14, 0xd8a1e681);
    StepG(b, c, d, a, words[4], 20, 0xe7d3fbc8);
    StepG(a, b, c, d, words[9], 5, 0x21e1cde6);
    StepG(d, a, b, c, words[14], 9, 0xc33707d6);
    StepG(c, d, a, b, words[3], 14, 0xf4d50d87);
    StepG(b, c, d, a, words[8], 20, 0x455a14ed);
    StepG(a, b, c, d, words[13], 5, 0xa9e3e905);
    StepG(d, a, b, c, words[2], 9, 0xfcefa3f8);
    StepG(c, d, a, b, words[7], 14, 0x676f02d9);
    StepG(b, c, d, a, words[12], 20, 0x8d2a4c8a);

    // Round 3
    StepH(a, b, c, d, words[5], 4, 0xfffa3942);
    StepH(d, a, b, c, words[8], 11, 0x8771f681);
    StepH(c, d, a, b, words[11], 16, 0x6d9d6122);
    StepH(b, c, d, a, words[14], 23, 0xfde5380c);
    StepH(a, b, c, d, words[1], 4, 0xa4beea44);
    StepH(d, a, b, c, words[4], 11, 0x4bdecfa9);
    StepH(c, d, a, b, words[7], 16, 0xf6bb4b60);
    StepH(b, c, d, a, words[10], 23, 0xbebfbc70);
    StepH(a, b, c, d, words[13], 4, 0x289b7ec6);
    StepH(d, a, b, c, words[0], 11, 0xeaa127fa);
    StepH(c, d, a, b, words[3], 16, 0xd4ef3085);
    StepH(b, c, d, a, words[6], 23, 0x04881d05);
    StepH(a, b, c, d, words[9], 4, 0xd9d4d039);
    StepH(d, a, b, c, words[12], 11, 0xe6db99e5);
    StepH(c, d, a, b, words[15], 16, 0x1fa27cf8);
    StepH(b, c, d, a, words[2], 23, 0xc4ac5665);

    // Round 4
    StepI(a, b, c, d, words[0], 6, 0xf4292244);
    StepI(d, a, b, c, words[7], 10, 0x432aff97);
    StepI(c, d, a, b, words[14], 15, 0xab9423a7);
    StepI(b, c, d, a, words[5], 21, 0xfc93a039);
    StepI(a, b, c, d, words[12], 6, 0x655b59c3);
    StepI(d, a, b, c, words[3], 10, 0x8f0ccc92);
    StepI(c, d, a, b, words[10], 15, 0xffeff47d);
    StepI(b, c, d, a, words[1], 21, 0x85845dd1);
    StepI(a, b, c, d, words[8], 6, 0x6fa87e4f);
    StepI(d, a, b, c, words[15], 10, 0xfe2ce6e0);
    StepI(c, d, a, b, words[6], 15, 0xa3014314);
    StepI(b, c, d, a, words[13], 21, 0x4e0811a1);
    StepI(a, b, c, d, words[4], 6, 0xf7537e82);
    StepI(d, a, b, c, words[11], 10, 0xbd3af235);
    StepI(c, d, a, b, words[2], 15, 0x2ad7d2bb);
    StepI(b, c, d, a, words[9], 21, 0xeb86d391);

    m_state[0] += a;
    m_state[1] += b;
    m_state[2] += c;
    m_state[3] += d;
    Fill((unsigned char *)words, 0, sizeof(words));
}

// MD5::update -- takes more bytes into the digest. A text gives the name.
void MD5::update(const unsigned char *input, unsigned int length)
{
    if (m_bFinalized) {
        Quazal::Log::Printf(Quazal::LOG_CRITICAL, L"MD5::update:  Can't update a finalized digest!");
        return;
    }
    unsigned int index = (m_count[0] >> 3) & 0x3f;
    if ((m_count[0] += length << 3) < (length << 3)) {
        m_count[1]++;
    }
    m_count[1] += length >> 29;
    unsigned int space = 64 - index;
    unsigned int i;
    if (length >= space) {
        Copy(m_buffer + index, input, space);
        Transform(m_buffer);
        for (i = space; i + 63 < length; i += 64) {
            Transform(input + i);
        }
        index = 0;
    } else {
        i = 0;
    }
    Copy(m_buffer + index, input + i, length - i);
}

// MD5::update -- takes the rest of a file into the digest and closes the file.
void MD5::update(FILE *file)
{
    unsigned char buffer[1024];
    unsigned int length;
    while ((length = fread(buffer, 1, 1024, file)) != 0) {
        update(buffer, length);
    }
    fclose(file);
}

// MD5::finalize -- fills up the last block and writes the digest. The name follows from the texts.
void MD5::finalize()
{
    if (m_bFinalized) {
        return;
    }
    unsigned char bits[8];
    Encode(bits, m_count, 8);
    unsigned int index = (m_count[0] >> 3) & 0x3f;
    unsigned int padding = index < 56 ? 56 - index : 120 - index;
    update(s_padding, padding);
    update(bits, 8);
    Encode(m_digest, m_state, 16);
    // Clears the first byte only: the size is that of an element.
    Fill(m_buffer, 0, sizeof(*m_buffer));
    m_bFinalized = true;
}

// MD5::MD5 -- the digest of a file, which is closed afterwards.
MD5::MD5(FILE *file)
{
    Init();
    update(file);
    finalize();
}
