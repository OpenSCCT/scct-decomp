// no-game-data: synthetic
// A function of this source file never means the FPadded of missed.h.
struct FLocalPair {
	int FPadded;
};

// Reads the member that shares its name with a type it cannot see.
int ReadPair( FLocalPair *Pair ) {
	return Pair->FPadded;
}
