// versus_ubi_ladder_results_end.cpp -- whether a ladder has no more lines

#include "versus_ubi_ladder_results.h"

// FAKEMATCH: the original is a member of CLadderResults itself, which its header does not declare.
class CLadderResultsWithEnd : public CLadderResults {
public:
    bool IsAtEnd();
};

// CLadderResults::IsAtEnd
bool CLadderResultsWithEnd::IsAtEnd()
{
    if ( Entries.end() == Current ) {
        return true;
    }
    return false;
}
