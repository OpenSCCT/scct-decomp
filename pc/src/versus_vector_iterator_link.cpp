// versus_vector_iterator_link.cpp -- the array constructor helper as retail keeps it
//
// The compiler emits one copy of its array constructor helper (0x4bf0) per object, and the link
// uses the first. Retail functions call that copy where a copy from an ordinary object would go
// inline, so the first retail object was compiled without automatic inlining. This file stands in
// for that object. versus_vector_iterator_users.cpp holds the helper to its ordinary convention.
// Never a unit.

struct FIteratorElement {
    int First;
    int Second;

    FIteratorElement() : First(1), Second(2) {}
};

void UseElements(FIteratorElement *Elements);

// FAKEMATCH: the original is an unidentified array in the first object of the program that has one.
#pragma auto_inline(off)
void MakeElements()
{
    FIteratorElement Elements[6];
    UseElements(Elements);
}
