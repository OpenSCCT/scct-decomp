// xml_parser.h -- the reader of XML text: pieces, attributes and the tree of a document
//
// All names in this file are invented. The five entities and the "!--" of a comment are in the binary.
#ifndef CAMPAIGN_LIB_HAVOK_XML_XML_PARSER_H
#define CAMPAIGN_LIB_HAVOK_XML_XML_PARSER_H

#include "../hk_array.h"
#include "../hk_stack_array.h"
#include "../text_string.h"
#include "line_counting_reader.h"
#include "linked_tree.h"

// What the blocks of the parser are allocated for.
enum { HK_USE_XML = 1 };

// What the functions of the parser give.
enum { HK_XML_OK = 0, HK_XML_FAILED = 1 };

// Text that is gathered piece by piece.
class hkXmlText : public hkArray<char> {
public:
    hkXmlText() {}
    // Only looks at characters that belong to somebody else.
    hkXmlText(char* text, int length) : hkArray<char>(text, length, length | NOT_OWNED) {}
    __forceinline ~hkXmlText() {}

    void insertAt(int index, const hkArray<char>& text);
    void truncate(int length) { m_size = length; }
    // Puts a 0 behind the text.
    __forceinline void terminate()
    {
        if (m_size == getCapacity()) {
            hkArrayFunctions::reserveMore(this, sizeof(char));
        }
        m_data[m_size] = 0;
        ++m_size;
    }
};

// A name with its value.
class hkXmlAttribute {
public:
    HK_SIZED_ALLOCATION(hkXmlAttribute, HK_USE_XML)
    void* operator new(unsigned int, void* place) { return place; }

    hkXmlAttribute() {}
    hkXmlAttribute(const hkString& name, const hkString& value) : m_name(name), m_value(value) {}
    __forceinline ~hkXmlAttribute() {}

    hkString m_name;
    hkString m_value;
};

// The attributes of an element.
class hkXmlAttributes : public hkArray<hkXmlAttribute> {
public:
    __forceinline ~hkXmlAttributes()
    {
        for (int i = 0; i < m_size; ++i) {
            m_data[i].~hkXmlAttribute();
        }
    }

    __forceinline void append(const hkXmlAttribute& attribute)
    {
        int size = m_size;
        if (size == getCapacity()) {
            reserveDoubling(size ? 2 * size : 1);
        }
        m_size = size + 1;
        new (m_data + size) hkXmlAttribute(attribute);
    }
};

// A piece of a document (table at 0x11177bdc).
class hkXmlToken : public hkBaseObject {
public:
    __forceinline void* operator new(unsigned int numBytes)
    {
        void* p = hkMemoryInstance->allocateChunk(numBytes, HK_USE_XML);
        static_cast<hkBaseObject*>(p)->m_memorySize = (unsigned short)numBytes;
        return p;
    }
    void operator delete(void* p)
    {
        hkMemoryInstance->deallocateChunk(p, static_cast<hkBaseObject*>(p)->m_memorySize, HK_USE_XML);
    }

    enum Type { START = 1, END, CHARACTERS };

    hkXmlToken(Type type) : m_type(type) {}

    Type m_type;
};

// The start of an element (table at 0x11177be8).
class hkXmlStart : public hkXmlToken {
public:
    hkXmlStart(const hkString& name);

    // The value of an attribute, or otherwise when the element has none of that name.
    const char* getAttribute(const char* name, const char* otherwise) const;

    hkString m_name;
    hkXmlAttributes m_attributes;
};

// The end of an element (table at 0x11177be0).
class hkXmlEnd : public hkXmlToken {
public:
    hkXmlEnd(const hkString& name);

    hkString m_name;
};

// The text between two elements (table at 0x11177be4).
class hkXmlCharacters : public hkXmlToken {
public:
    __forceinline hkXmlCharacters(const hkString& text) : hkXmlToken(CHARACTERS), m_text(text) {}

    // Puts the characters in the place of the entities.
    int expandEntities(hkBool collapseSpace);

    hkString m_text;
};

// An element with everything in it.
class hkXmlTree {
public:
    void clear();
    hkLinkedTree::Node* append(hkLinkedTree::Node* parent, hkXmlToken* const& token);
    hkXmlToken** getToken(hkLinkedTree::Node* node);
    hkLinkedTree::Node* getFirst();
    hkLinkedTree::Node* getParent(hkLinkedTree::Node* node);

    hkLinkedTree::DestroyValue m_destroyToken;
    hkLinkedTree m_tree;
};

// Takes the text of a reader apart (table at 0x11177bd8).
class hkXmlParser : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_ARCHIVE)

    hkXmlParser(hkStreamReader* reader);
    virtual ~hkXmlParser();

    // The next piece of the document. The caller owns it.
    int nextToken(hkXmlToken** token);
    // Reads up to the end of the element that start begins.
    int readTree(hkXmlStart* start, hkXmlTree* tree);
    // The same for the element that comes next.
    int readTree(hkXmlTree* tree);

    hkLineCountingReader* m_reader;
    // The end of an element that has no content.
    hkXmlToken* m_pending;
};

// Copies text and puts the characters in the place of the entities. Returns the length, or -1 for an unknown
// entity.
int __cdecl hkExpandXmlEntities(char* to, const char* from, hkBool collapseSpace);

#endif // CAMPAIGN_LIB_HAVOK_XML_XML_PARSER_H
