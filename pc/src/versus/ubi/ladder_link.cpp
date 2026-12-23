// ladder_link.cpp -- the rows of a ladder, linked in as context
//
// FLadderRows::Empty is TArray<FLadderRow>::Empty; its body follows the unit in
// service/ubi_client_tick_requests.cpp. noinline stands for the callers this link does not have,
// and FPlainArray::Empty for FArray::Empty, whose body retail's callers do not know. Never a unit
// of
// its own.
#include "../build.h"
#include "ubi_arrays.h"
#include "../service/ubi_client.h"
#include "../service/ubi_ladder.h"

class FPlainArray {
public:
    void Empty(INT ElementSize, INT Slack);
};

// FLadderRows::Empty
__declspec(noinline) void FLadderRows::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FLadderRow();
    ((FPlainArray *)this)->Empty(sizeof(FLadderRow), Slack);
}
