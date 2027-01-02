// result_class.h -- the result of an operation of the Quazal Net-Z library, from Result.cpp
#ifndef CAMPAIGN_QUAZAL_RESULT_CLASS_H
#define CAMPAIGN_QUAZAL_RESULT_CLASS_H

#define CAMPAIGN_QUAZAL_RESULT_H        // this header takes the place of the other one

#include "quazal_string.h"
#include "root_object.h"

namespace Quazal {

// Values that a result holds. The top bit marks a failure. The names are invented.
enum ResultCode {
    RESULT_SUCCESS = 0x10001,
    RESULT_FAILURE = 0x80010001,
    RESULT_CALL_SUCCESS = 0x60001,
    RESULT_CALL_POSTPONED = 0x60002,
    RESULT_NOT_IMPLEMENTED = 0x80010002,
    RESULT_ACCESS_DENIED = 0x80010006,
    RESULT_INVALID_PARAMETERS = 0x8001000a,
    RESULT_TIMEOUT = 0x8001000b,
    RESULT_TEXT_TOO_LONG = 0x8001000f,
    RESULT_STATION_NOT_REACHED = 0x80060001,
    RESULT_TARGET_STATION_DISCONNECT = 0x80060002,
    RESULT_LOCAL_STATION_LEAVING = 0x80060003,
    RESULT_OBJECT_NOT_FOUND = 0x80060004,
    RESULT_INVALID_ROLE = 0x80060005,
    RESULT_CALL_TIMEOUT = 0x80060006,
    RESULT_RMC_DISPATCH_FAILED = 0x80060007,
    RESULT_MIGRATION_IN_PROGRESS = 0x80060008,
    RESULT_NO_AUTHORITY = 0x80060009
};

// A code with the place in the source that made it. Result.cpp names the class; its members' names are invented.
// VIEW: Result with its base class and its destructor, to be joined with result.h
class Result : public RootObject {
public:
    Result();                                                                               // 0x4aaff0
    Result(const ResultCode &code);                                                       // 0x4ab010
    Result(const ResultCode &code, const wchar_t *file, const unsigned int &line);        // 0x4ab030
    Result(const bool &success);                                                            // 0x4ab050

    bool operator==(const ResultCode &code) const;  // 0x4ab080
    bool operator==(const bool &success) const;     // 0x4ab090
    operator bool() const;                          // 0x4ab0b0
    Result &operator=(const bool &success);         // 0x4ab0c0
    Result &operator=(const unsigned int &code);    // 0x4ab0f0
    Result &operator=(const ResultCode &code);           // 0x4ab110
    Result &operator=(const Result &other);         // 0x4ab130

    ResultCode GetCode() const { return (ResultCode)m_code; }
    void Trace(unsigned int unread) const;          // 0x4ab150
    void Describe(String *text) const;              // 0x4ab160

private:
    unsigned int m_code;        // +0x00
    const wchar_t *m_file;      // +0x04
    unsigned int m_line;        // +0x08
};

// Is -- whether a result is a success or a failure. The name is invented.
inline bool Is(const Result &result, const bool &success)
{
    return result == success;
}

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_RESULT_CLASS_H
