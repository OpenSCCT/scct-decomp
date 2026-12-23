// versus_ubi_ladder_link.cpp -- the rows of a ladder, linked in as context
//
// FLadderRows::Empty is TArray<FLadderRow>::Empty; its body follows the unit in
// versus_ubi_client_tick_requests.cpp. noinline stands for the callers this link does not have, and
// FPlainArray::Empty for FArray::Empty, whose body retail's callers do not know. Never a unit of
// its own.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"
#include "versus_ubi_ladder.h"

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
