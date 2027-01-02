// log_output_console.cpp -- writes the lines of the log to the console of the program
#include <stdio.h>
#include <wchar.h>

#include "quazal_string.h"
#include "root_object.h"

namespace Quazal {

// A line that is ready to be written. The names are invented.
class LogLine {
public:
    virtual ~LogLine();                         // slot 0
    virtual const wchar_t *GetText();           // slot 1
};

// Writes to the standard output. The names are invented.
class ConsoleLogDevice : public RootObject {
public:
    virtual void Write(LogLine *line);          // slot 0: 0x4c7340
};

// ConsoleLogDevice::Write -- writes one line at once. The name is invented.
void ConsoleLogDevice::Write(LogLine *line)
{
    wprintf(L"%s\n", line->GetText());
    fflush(stdout);
}

} // namespace Quazal
