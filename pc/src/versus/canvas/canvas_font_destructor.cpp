// canvas_font_destructor.cpp -- UFont: destruction
#include "font.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
#include "../core/array_free.h"

// Out of line here as in the retail link.
template<class T> __declspec(noinline) TArray<T>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(T));
}

// FCharacterMap::~FCharacterMap (versus-vd-110ca0), here for the link alone
__declspec(noinline) FCharacterMap::~FCharacterMap()
{
    if (Hash)
        GMalloc->Free(Hash);
    Hash = 0;
    HashCount = 0;
}

// UFont::~UFont
UFont::~UFont()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_FontDestructor(UFont *A, UFont *B)
{
    A->UFont::~UFont();
    B->UFont::~UFont();
    Escape(A);
}
