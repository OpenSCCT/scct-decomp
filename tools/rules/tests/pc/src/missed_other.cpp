// no-game-data: synthetic
int GBounded[5];

// FAKEMATCH: the original has one function; the switch picks a copy.
#define MISSED_SWITCH

#ifdef MISSED_SWITCH
// Compiled only because the marked macro is defined.
int ReadSwitched() {
	return GBounded[0];
}
#endif

// A function of this source file never means the FPadded of missed.h.
struct FLocalPair {
	int FPadded;
};

// Reads the member that shares its name with a type it cannot see.
int ReadPair( FLocalPair *Pair ) {
	return Pair->FPadded;
}
