// no-game-data: synthetic
// The other half of spelling_a.cpp: the same names, spelled or scoped another way.
#include "spelling.h"

class __declspec(novtable) IWriter {
public:
	virtual int Write( int Value ) = 0;
};

typedef int (IWriter::*FWriteCall)( int ) const;
typedef int INT;
typedef int *PINT;
typedef unsigned char BYTE;

static BYTE Counter;

#if 0
struct FScale {
	long pad;
};
#endif

// Reads a table and a node that the header declares.
INT ReadTable( INT Index ) {
	return GTable[Index] + GFirst->Next + Counter;
}
