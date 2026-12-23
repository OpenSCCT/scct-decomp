// versus_ubi_ladder_results_end.cpp -- whether a ladder has no more lines

#include "versus_ubi_ladder_results.h"

// CLadderResults::IsAtEnd
bool CLadderResults::IsAtEnd()
{
    if ( Entries.end() == Current ) {
        return true;
    }
    return false;
}
