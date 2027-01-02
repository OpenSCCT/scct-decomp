// error_path.cpp -- how the error filter shortens the path of a source file
//
// The names are invented.
#include "error_filter.h"

// The characters between the parts of a path.
extern const char hkPathSeparators[]; // 0x11149920, two of them

// Returns the part behind the last separator.
const char* hkDefaultErrorFilter::getFileName(const char* path)
{
    for (int i = 0; i < 2; ++i) {
        const char* separator = hkString::findLast(path, hkPathSeparators[i]);
        if (separator) {
            path = separator + 1;
        }
    }
    return path;
}
