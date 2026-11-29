// versus_event_text.cpp -- writes a ubi.com GameService event message to a text string,
// at file offset 0x261680 (VA 0x10b61680).
//
// The string is the STLport string the diagnostic name unit appends to; the inline members
// below repeat that unit's reading of the library's append chain, whose two out-of-line ends
// this function calls. The insertion class, its operators and every other name are
// invented; the texts, the 32-byte number buffer and the member offsets are the binary's.
#include "versus_build.h"
#include "versus_cldata.h"
#include "versus_event_name.h"
#include <stdio.h>
#include <string.h>

namespace _STL {
    struct input_iterator_tag {};
    struct forward_iterator_tag : input_iterator_tag {};
    struct bidirectional_iterator_tag : forward_iterator_tag {};
    struct random_access_iterator_tag : bidirectional_iterator_tag {};
    struct false_type {};

    template<class T> inline random_access_iterator_tag iterator_category(const T *)
    {
        return random_access_iterator_tag();
    }

    template<class T, class Traits, class Alloc> class basic_string {
    public:
        basic_string &_M_append(const T *First, const T *Last, const forward_iterator_tag &);

        basic_string &_M_append_dispatch(const T *First, const T *Last, const false_type &)
        {
            return _M_append(First, Last, iterator_category(First));
        }

        basic_string &append(const T *First, const T *Last)
        {
            return _M_append_dispatch(First, Last, false_type());
        }

        basic_string &append(const T *Text)
        {
            return append(Text, Text + Traits::length(Text));
        }
    };

    template<> struct char_traits<char> {
        static unsigned int length(const char *Text) { return strlen(Text); }
    };
}

class EventText : public clDataText {
public:
    EventText &operator<<(const char *Text)
    {
        append(Text);
        return *this;
    }

    EventText &operator<<(int Value)
    {
        char Buffer[32];
        sprintf(Buffer, "%d", Value);
        append(Buffer);
        return *this;
    }

    EventText &operator<<(short Value)
    {
        return *this << (int)Value;
    }
};

// UnkType_10b614e0::Write
// Appends what Print writes to the console: the target name, the event name, the sender and
// every message byte.
void UnkType_10b614e0::Write(EventText &Text)
{
    char Name[128];
    unsigned int i;

    CopyTargetName(unk_0d, Name);
    Text << Name << ":";
    CopyEventName(Name);
    Text << Name << ":   ";
    Text << "  Sender=" << unk_18;
    Text << "  Message=";
    for (i = 0; i < unk_14; i++) {
        Text << unk_10[i] << "-";
    }
    Text << "\n";
}
