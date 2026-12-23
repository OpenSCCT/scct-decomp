// no-game-data: synthetic
// Branches whose brackets do not pair, and the other body of a type.
struct FHiddenCompiler {
	char X;
};

#define HIDDEN_LIST( List ) List

// The prototype is of HiddenPrototype, not of the macro.
int HiddenPrototype HIDDEN_LIST( ( int Count ) );

// Reads the body hidden.cpp leaves out.
int ReadOtherCompiler( FHiddenCompiler *Value ) {
	return Value->X;
}

// The checker must come to an end here.
int EndHiddenBranches() {
#ifdef HIDDEN_ONE
	return 1;
#else
#ifdef HIDDEN_TWO
	return 2;
} void HiddenBetween() {
#else
	return 3;
#endif
#endif
}
