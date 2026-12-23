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
