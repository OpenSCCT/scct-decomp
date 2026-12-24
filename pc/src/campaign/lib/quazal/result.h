// result.h -- the result of an operation of the Quazal Net-Z library, from Result.cpp
#ifndef CAMPAIGN_QUAZAL_RESULT_H
#define CAMPAIGN_QUAZAL_RESULT_H

#include "quazal_string.h"

namespace Quazal {

// Values that a result holds. The top bit marks a failure. The names are invented.
enum ResultCode {
    RESULT_SUCCESS = 0x10001,
    RESULT_FAILURE = 0x80010001,
    RESULT_TEXT_TOO_LONG = 0x8001000f
};

// A code with the place in the source that made it. Result.cpp names the class; its members' names are invented.
class Result {
public:
    Result();                                                                               // 0x4aaff0
    Result(const ResultCode &code);                                                       // 0x4ab010
    Result(const ResultCode &code, const wchar_t *file, const unsigned int &line);        // 0x4ab030
    Result(const bool &success);                                                            // 0x4ab050

    bool operator==(const Result &other) const;     // 0x4ab080
    bool operator==(const bool &success) const;     // 0x4ab090
    operator bool() const;                          // 0x4ab0b0
    Result &operator=(const bool &success);         // 0x4ab0c0
    Result &operator=(const unsigned int &code);    // 0x4ab0f0
    Result &operator=(const ResultCode &code);           // 0x4ab110
    Result &operator=(const Result &other);         // 0x4ab130

    void Trace(unsigned int unread) const;          // 0x4ab150
    void Describe(String *text) const;              // 0x4ab160

private:
    unsigned int m_code;        // +0x00
    const wchar_t *m_file;      // +0x04
    unsigned int m_line;        // +0x08
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_RESULT_H
