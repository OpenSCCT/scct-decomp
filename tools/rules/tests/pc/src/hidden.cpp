// no-game-data: synthetic
// Every row here is a finding one spelling could hide from the checker.
#include "hidden.h"

HIDDEN_EXTERN int GHiddenCount;
extern class FHiddenOwner *GHiddenOwner;
volatile int GHiddenMask;
int GHiddenTable[4];

#ifdef HIDDEN_NEVER
stray words in text no build compiles
#endif
extern "C" {
struct FHiddenState {
	int ( *Read ) HIDDEN_ARGS( ( int ) );
	int pad3;
};
}

#ifdef _MSC_VER
struct FHiddenCompiler {
	int X;
};
#else
struct FHiddenCompiler {
	char X;
};
#endif

// The macro spells the extern.
int ReadHiddenCount() {
	return GHiddenCount;
}

// One keyword here, the other in the header.
int HasHiddenOwner() {
	return GHiddenOwner != 0;
}

// The header declares the table without its bound.
int ReadHiddenTable( int Index ) {
	return GHiddenTable[Index];
}

// The parameter has the spelling of a type, so this is no declaration.
int TestHiddenMask( int HiddenFlags ) {
	return ( HiddenFlags & GHiddenMask ) != 0;
}

// Only the macros' own parameter and member have the spelling of these locals.
int AreaOfHiddenBox( FHiddenBox *Shape ) {
	int Side, Width;
	return HIDDEN_SQUARE( 3 ) + HIDDEN_WIDTH( Shape );
}

// A type inside a function has members too.
int ReadHiddenLocal() {
	struct FLocal {
		int X;
		int pad4;
	} Local;
	Local.X = 1;
	return Local.X;
}

// Stray text stands before the block that holds the type.
int ReadHiddenState( FHiddenState *State ) {
	return State->Read( 0 );
}

// A macro stands before the type's name.
int ReadHiddenPlane( FHiddenPlane *Plane ) {
	return Plane->X;
}

// The compiler defines __cplusplus.
int ReadHiddenCpp( FHiddenCpp *Value ) {
	return Value->X;
}

// The compiler defines _MSC_VER: hidden_other.cpp has the body it leaves out.
int ReadHiddenCompiler( FHiddenCompiler *Value ) {
	return Value->X;
}

// Not a finding: a use under #if 0 counts, an open question in the README. It follows a
// string that looks like a comment.
int ReadHiddenString() {
	int Kept;
#if 0
	Print( "/*" );
	Kept = 1;
#endif
	return 0;
}
