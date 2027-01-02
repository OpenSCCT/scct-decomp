// result.cpp -- the result of an operation of the Quazal Net-Z library, from Result.cpp
#include "result.h"

namespace Quazal {

// Result::Result -- a failure without a code of its own. Result.cpp names the class.
Result::Result() : m_code(RESULT_FAILURE), m_file(L"Result.cpp"), m_line(0x14)
{
}

// Result::Result -- holds a code. Result.cpp names the class.
Result::Result(const ResultCode &code) : m_code(code), m_file(L"Result.cpp"), m_line(0x1b)
{
}

// Result::Result -- holds a code and the place that made it. Result.cpp names the class.
Result::Result(const ResultCode &code, const wchar_t *file, const unsigned int &line)
    : m_code(code), m_file(file), m_line(line)
{
}

// Result::Result -- turns true into success and false into failure. Result.cpp names the class.
Result::Result(const bool &success)
    : m_code(success ? RESULT_SUCCESS : RESULT_FAILURE), m_file(L"Result.cpp"), m_line(0x29)
{
}

// Result::operator== -- compares the codes only. Result.cpp names the class.
bool Result::operator==(const ResultCode &code) const
{
    return m_code == (unsigned int)code;
}

// Result::operator== -- compares success with a truth value. Result.cpp names the class.
bool Result::operator==(const bool &success) const
{
    return (bool)*this == success;
}

// Result::operator bool -- true for success. Result.cpp names the class.
Result::operator bool() const
{
    return (m_code & 0x80000000) == 0;
}

// Result::operator= -- turns true into success and false into failure. Result.cpp names the class.
Result &Result::operator=(const bool &success)
{
    m_code = success ? RESULT_SUCCESS : RESULT_FAILURE;
    m_file = L"Result.cpp";
    m_line = 0x40;
    return *this;
}

// Result::operator= -- takes a code. Result.cpp names the class.
Result &Result::operator=(const unsigned int &code)
{
    m_code = code;
    m_file = L"Result.cpp";
    m_line = 0x48;
    return *this;
}

// Result::operator= -- takes a code. Result.cpp names the class.
Result &Result::operator=(const ResultCode &code)
{
    m_code = code;
    m_file = L"Result.cpp";
    m_line = 0x50;
    return *this;
}

// Result::operator= -- copies code and place. Result.cpp names the class.
Result &Result::operator=(const Result &other)
{
    m_code = other.m_code;
    m_file = other.m_file;
    m_line = other.m_line;
    return *this;
}

// Result::Trace -- does nothing in this build. The name is invented.
void Result::Trace(unsigned int) const
{
}

// Result::Describe -- writes the code and, when it is known, the place as text. The name is invented.
void Result::Describe(String *text) const
{
    if (m_file == 0) {
        String::Format(text, L"ReturnCode 0x%x", m_code);
    } else {
        String::Format(text, L"ReturnCode 0x%x, origin %s, line %d", m_code, m_file, m_line);
    }
}

} // namespace Quazal
