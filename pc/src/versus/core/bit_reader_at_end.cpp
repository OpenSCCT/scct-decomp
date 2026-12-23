// bit_reader_at_end.cpp -- the end test of a bit reader
#include "../net/actor_channel.h"

// The archive slots after those net/actor_channel.h declares.
class FBitReaderEnd : public FBitReader {
public:
    UBOOL AtEnd() const;
};

// FBitReader::AtEnd
UBOOL FBitReaderEnd::AtEnd() const
{
    return ArIsError || Pos == Num;
}
