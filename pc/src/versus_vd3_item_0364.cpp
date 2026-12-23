// Work item 0364: Versus RVA 0xa2960.
// An out-of-line TArray<T> destructor compiled /GL (this on the stack, ret 4)
// for an element of 200 bytes. The element type is unknown; its name is neutral.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"


class FArray
{
public:
	void* Data;
	INT ArrayNum;
	INT ArrayMax;
	FArray() : Data( 0 ), ArrayNum( 0 ), ArrayMax( 0 ) {}
	~FArray()
	{
		if( Data )
		{
			GMalloc->Free( Data );
			Data = 0;
		}
		ArrayNum = 0;
	}
	void Remove( INT Index, INT Count, INT ElementSize );
};

template<class T> class TArray : public FArray
{
public:
	TArray() {}
	__declspec(noinline) ~TArray()
	{
		FArray::Remove( 0, ArrayNum, sizeof(T) );
	}
};

// A plain-data element (no destructor).
struct UnnamedElement_a2960 { char Bytes[200]; };

template class TArray<UnnamedElement_a2960>;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_a2960(TArray<UnnamedElement_a2960> *A) { Escape(&GMalloc); A->~TArray(); }
