// mopp_open_list.cpp -- hkMoppOpenList and hkMoppFreeList, which the builder of the tree works with
//
// The names in this file are invented.
#include "mopp_splitter.h"

// Retail has the inline functions of these classes once each, apart from their callers.
template class hkMoppFreeList<hkMoppInnerNode>;
template class hkMoppFreeList<hkMoppTerminalNode>;
template hkMoppPrimitive** hkAllocate<hkMoppPrimitive*>(int numElements, int use);
template void hkDeallocate<hkMoppPrimitive*>(hkMoppPrimitive** p);

hkMoppPrimitive* (hkMoppOpenList::*hkMoppOpenListGet)(int) = &hkMoppOpenList::get;
hkMoppPrimitive* (hkMoppOpenList::*hkMoppOpenListGetLast)() = &hkMoppOpenList::getLast;
int (hkMoppOpenList::*hkMoppOpenListGetSize)() = &hkMoppOpenList::getSize;
void (hkMoppOpenList::*hkMoppOpenListShrink)(int) = &hkMoppOpenList::shrink;
void (hkMoppOpenList::*hkMoppOpenListClear)() = &hkMoppOpenList::clear;
hkBool (hkMoppPrimitive::*hkMoppPrimitiveIsBefore)(const hkMoppPrimitive&) const
    = &hkMoppPrimitive::operator<;
unsigned int (*hkMinUnsigned)(unsigned int, unsigned int) = &hkMin;
unsigned int (*hkMaxUnsigned)(unsigned int, unsigned int) = &hkMax;

// Makes a list and throws one away, which gives the constructor and the destructor.
hkMoppOpenList* hkMakeMoppOpenList(int capacity)
{
    return new hkMoppOpenList(capacity);
}
void hkFreeMoppOpenList(hkMoppOpenList* list)
{
    delete list;
}

// Puts a shape in its place. The list is sorted, the shape that ends last comes first.
void hkMoppOpenList::insert(hkMoppPrimitive* primitive)
{
    hkReal max = primitive->m_max;
    int i;
    for (i = m_size - 1; i >= 0; --i) {
        if (!m_primitives[i] || !(m_primitives[i]->m_max < max)) {
            break;
        }
        m_primitives[i + 1] = m_primitives[i];
    }
    m_primitives[i + 1] = primitive;
    m_size++;
}

// Takes away the shapes that end before a cut.
void hkMoppOpenList::removeBelow(hkReal max)
{
    for (int i = m_size - 1; i >= 0; --i) {
        if (!m_primitives[i] || !(m_primitives[i]->m_max < max)) {
            break;
        }
        m_last = m_primitives[i];
        m_primitives[i] = 0;
        m_size--;
    }
}
