// no-game-data: synthetic
#ifndef SPELLING_H
#define SPELLING_H

#define SHIFTED( value ) ( ( value ) << Shift )
#define SPELLING_IMPORT extern __declspec(dllimport)

// Both branches open the same body.
#ifdef SPELLING_AS_CLASS
class FScale {
public:
#else
struct FScale {
#endif
	int Value;
	FScale( int InValue ) : Value( InValue ) {}
	FScale operator*( int Factor ) const;
	operator int() const;
};

struct FNode {
	int Next;
};

template<class T> struct TSlot {
	T Value;
};

// The members sit in a file of their own; Level is not a global.
struct FHolder {
#include "spelling_members.inl"
};

extern FNode *GFirst;
extern int GTable[4];
extern const int GLimit;

#endif
