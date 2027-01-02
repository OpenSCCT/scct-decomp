// xml_parser.cpp -- hkXmlParser, the reader of XML text

#include "xml_parser.h"

// hkXmlText::insertAt
void hkXmlText::insertAt(int index, const hkArray<char>& text)
{
    int numNew = text.m_size;
    int newSize = m_size + numNew;
    int numBehind = m_size - index;
    reserveDoubling(newSize);
    copyBackwards(m_data + index + numNew, m_data + index, numBehind);
    copyBackwards(m_data + index, text.m_data, numNew);
    m_size = newSize;
}

// hkXmlEnd::hkXmlEnd
hkXmlEnd::hkXmlEnd(const hkString& name) : hkXmlToken(END), m_name(name)
{
}

// hkXmlStart::hkXmlStart
hkXmlStart::hkXmlStart(const hkString& name) : hkXmlToken(START), m_name(name)
{
}

// hkXmlStart::getAttribute
const char* hkXmlStart::getAttribute(const char* name, const char* otherwise) const
{
    for (int i = 0; i < m_attributes.getSize(); ++i) {
        if (hkString::compare(m_attributes.m_data[i].m_name.getText(), name) == 0) {
            return m_attributes.m_data[i].m_value.getText();
        }
    }
    return otherwise;
}

// hkXmlCharacters::expandEntities
int hkXmlCharacters::expandEntities(hkBool collapseSpace)
{
    hkStackArray<char> text(m_text.getLength() + 1);

    if (hkExpandXmlEntities(text.begin(), m_text.getText(), collapseSpace) != -1) {
        m_text.assign(text.begin());
        return HK_XML_OK;
    }
    return HK_XML_FAILED;
}

// hkXmlParser::readTree
int hkXmlParser::readTree(hkXmlStart* start, hkXmlTree* tree)
{
    hkInStream stream(m_reader);

    tree->clear();
    hkLinkedTree::Node* parent = tree->append(tree->getFirst(), start);
    hkXmlToken* token = 0;

    while (nextToken(&token) == HK_XML_OK) {
        if (token == 0) {
            return HK_XML_OK;
        }
        switch (token->m_type) {
        case hkXmlToken::START:
            parent = tree->append(parent, token);
            break;
        case hkXmlToken::END: {
            hkXmlToken* open = *tree->getToken(parent);
            if (open->m_type != hkXmlToken::START) {
                return HK_XML_FAILED;
            }
            if (hkString::compare(static_cast<hkXmlStart*>(open)->m_name.getText(),
                    static_cast<hkXmlEnd*>(token)->m_name.getText())
                != 0) {
                return HK_XML_FAILED;
            }
            if (open->m_type != hkXmlToken::START) {
                return HK_XML_FAILED;
            }
            parent = tree->getParent(parent);
            delete token;
            if (parent == 0) {
                return HK_XML_OK;
            }
            break;
        }
        case hkXmlToken::CHARACTERS:
            tree->append(parent, token);
            break;
        }
    }
    return HK_XML_FAILED;
}

// hkXmlParser::readTree
int hkXmlParser::readTree(hkXmlTree* tree)
{
    hkXmlToken* token;

    if (nextToken(&token) != HK_XML_OK) {
        return HK_XML_FAILED;
    }
    if (token == 0) {
        return HK_XML_OK;
    }
    if (token->m_type != hkXmlToken::START) {
        return HK_XML_FAILED;
    }
    return readTree(static_cast<hkXmlStart*>(token), tree);
}

// hkXmlTree::clear
void hkXmlTree::clear()
{
    hkLinkedTree::Node* node = m_tree.getFirst();
    while (node) {
        node = m_tree.remove(node, m_destroyToken);
    }
}

// hkXmlTree::append
hkLinkedTree::Node* hkXmlTree::append(hkLinkedTree::Node* parent, hkXmlToken* const& token)
{
    return m_tree.append(parent, &token, sizeof(token));
}

// hkXmlTree::getToken
hkXmlToken** hkXmlTree::getToken(hkLinkedTree::Node* node)
{
    return static_cast<hkXmlToken**>(m_tree.getValue(node));
}

// hkXmlTree::getFirst
hkLinkedTree::Node* hkXmlTree::getFirst()
{
    return m_tree.getFirst();
}

// hkXmlTree::getParent
hkLinkedTree::Node* hkXmlTree::getParent(hkLinkedTree::Node* node)
{
    return m_tree.getParent(node);
}

// hkXmlParser::hkXmlParser
hkXmlParser::hkXmlParser(hkStreamReader* reader) : m_reader(new hkLineCountingReader(reader)), m_pending(0)
{
}

// hkXmlParser::~hkXmlParser
hkXmlParser::~hkXmlParser()
{
    m_reader->removeReference();
    delete m_pending;
}

// What the parser uses of its arrays.
template int hkArray<hkXmlAttribute>::getSize() const;
template int hkArray<hkXmlAttribute>::getCapacity() const;
template hkXmlAttribute& hkArray<hkXmlAttribute>::operator[](int);
template void hkArray<hkXmlAttribute>::swap(hkArray<hkXmlAttribute>&);
template char& hkArray<char>::back();
template void hkArray<char>::clear();
template void hkArray<char>::popBack();
