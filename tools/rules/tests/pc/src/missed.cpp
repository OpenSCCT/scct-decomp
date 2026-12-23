// no-game-data: synthetic
// Every row here is a finding the checker once missed.
#include "missed.h"

extern int GBounded[4];

// Calls the member whose local is a finding.
void RemoveFirst( TList<int> *List ) {
	List->Remove( 0 );
}

// Calls the member that has no finding.
int HasNone( TList<int> *List ) {
	return List->IsEmpty();
}

// FAKEMATCH: the template line and the pragma stand between the mark and the function.
#pragma auto_inline( off )
template<class T> int CountOf( T *List ) {
	return List->Num;
}
#pragma auto_inline( on )

template void CopyElement( FPadded *To, const FPadded *From );
template int CountOf( TList<int> *List );
