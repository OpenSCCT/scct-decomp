// no-game-data: synthetic
// Nothing here conflicts with spelling_b.cpp: a finding on either file is a false positive.
#include "spelling.h"

class __declspec(novtable) IReader {
public:
	virtual int Read() = 0;
};

typedef int BOOL, INT, *PINT;
typedef int (IReader::*FReadCall)( char * ) const;

// An operator and a conversion are functions; the declarations behind them are not theirs.
FScale FScale::operator*( INT Factor ) const {
	return FScale( Value * Factor );
}

// The conversion is named by its type.
FScale::operator int() const {
	return this->Value;
}

typedef unsigned char BYTE;

static INT Counter;
struct FNode *GFirst;
int GTable[4];
extern const int GLimit = 9;

template<> struct TSlot<char> {
	char Small;
};

// The class of the object is a member's name here, not the type FNode.
INT ReadNode( FHolder *Holder, INT Extra = 0 ) {
	return Holder->FNode + Holder->Level + Counter + Extra + sizeof( TSlot<char> );
}

// A local of the function is used through a macro; a member of a local type is not a local.
INT ReadScaled( FScale *Scale ) {
	INT Shift = 2;
	struct FLocal {
		INT Unread;
	};
	INT OnlyInTrace = 3;

#if 0
	Trace( OnlyInTrace );
#endif
	return SHIFTED( Scale->Value ) + sizeof( FLocal );
}
