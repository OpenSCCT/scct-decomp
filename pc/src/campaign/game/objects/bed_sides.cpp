// bed_sides.cpp -- AEBed: a bed that somebody can lie on
#include "bed.h"

// AEBed::GetEnterSides: overrides the virtual function in slot 130. From which sides the bed can be used.
void AEBed::GetEnterSides(UBOOL &_bEnterRight, UBOOL &_bEnterLeft)
{
    _bEnterRight = bEnterRight;
    _bEnterLeft = bEnterLeft;
}
