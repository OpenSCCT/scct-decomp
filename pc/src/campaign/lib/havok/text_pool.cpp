// text_pool.cpp -- hkTextPool, which keeps one copy of each text
//
// The names in this file are invented.
#include "object_names.h"

const char* hkTextPool::add(const char* text)
{
    char* copy;
    if (m_texts->get(text, &copy) != 0) {
        copy = hkString::duplicate(text);
        m_texts->insert(copy, copy);
    }
    return copy;
}

hkTextPool::hkTextPool()
{
    m_texts = new hkStringMapOf<char*>;
}

hkTextPool::~hkTextPool()
{
    for (int i = m_texts->getFirst(); m_texts->isValid(i); i = m_texts->getNext(i)) {
        char* text = (char*)m_texts->getKey(i);
        hkMemoryInstance->deallocate(text);
    }
    delete m_texts;
}
