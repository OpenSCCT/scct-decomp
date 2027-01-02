// error_filter.cpp -- hkDefaultErrorFilter, which writes the messages that nobody switched off
//
// All names in this file are invented.
#include "error_filter.h"
#include "stack_tracer.h"

const char* hkDefaultErrorFilter::getFileName(const char* path)
{
    static const char s_separators[] = {'/', '\\'}; // 0x11149920
    for (int i = 0; i < 2; ++i) {
        const char* separator = hkString::findLast(path, s_separators[i]);
        if (separator) {
            path = separator + 1;
        }
    }
    return path;
}

void hkDefaultErrorFilter::writeMessage(
    const char* severity, int id, const char* text, const char* file, int line, hkBool withCalls)
{
    char number[12];
    hkString::sprintf(number, "0x%x", id);
    char buffer[512];
    hkOutStream stream(buffer, sizeof(buffer), true);
    stream << file << '(' << line << "): [" << number << "] " << severity << " : '" << text << "'\n";
    writeText(buffer);
    if (withCalls) {
        hkStackTracer tracer;
        int trace[20];
        int length = tracer.getStackTrace(trace, 20);
        if (length > 2) {
            writeText("Stack trace is:\n");
            // The first two calls are the filter's own.
            tracer.printStackTrace(trace + 2, length - 2, writeCall, this);
        }
    }
}

void hkDefaultErrorFilter::writeCall(const char* text, void* filter)
{
    static_cast<hkDefaultErrorFilter*>(filter)->writeText(text);
}

void hkDefaultErrorFilter::writeText(const char* text)
{
    hkFlush(*hkErrorHandler::getInstance()->getErrorStream() << text);
}

hkBool hkDefaultErrorFilter::isEnabled(int id)
{
    return m_disabled.findInline(id) == 0;
}

void hkDefaultErrorFilter::fatal(const char* severity, int id, const char* text, const char* file, int line)
{
    if (!isMuted(file, line, id)) {
        writeMessage(severity, id, text, file, line, true);
        *(int*)0 = 0;
    }
}

void hkDefaultErrorFilter::message(const char* severity, int id, const char* text, const char* file, int line)
{
    if (!isMuted(file, line, id)) {
        writeMessage(severity, id, text, file, line, true);
        *(int*)0 = 0;
    }
}

void hkDefaultErrorFilter::warning(const char* severity, int id, const char* text, const char* file, int line)
{
    if (!isMuted(file, line, id)) {
        writeMessage(severity, id, text, file, line, false);
    }
}

void hkDefaultErrorFilter::setEnabled(int id, hkBool isEnabled)
{
    if (isEnabled) {
        if (m_disabled.findInline(id)) {
            m_disabled.remove(id);
        }
    } else {
        if (!m_disabled.findInline(id)) {
            m_disabled[id] = 1;
        }
    }
}

void hkDefaultErrorFilter::beginThirdMark(const char* file, int line)
{
    hkSourceLine place;
    place.m_file = getFileName(file);
    place.m_line = line;
    if (!m_marks.find(place)) {
        m_marks[place] = 1;
    } else {
        ++m_marks[place];
    }
}

void hkDefaultErrorFilter::endMark(const char* file, int line)
{
    hkSourceLine place;
    place.m_file = getFileName(file);
    place.m_line = line;
    if (m_marks.find(place)) {
        if (m_marks[place]-- == 0) {
            m_marks.remove(place);
        }
    }
}
