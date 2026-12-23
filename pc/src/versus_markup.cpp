// versus_markup.cpp -- the XML parser of the Magma library (CMarkup)

#include "versus_markup.h"

#include <stdio.h>
#include <string.h>

// CMarkup::TokenPos::Match: compares the token with a name, or with the start of one.
bool CMarkup::TokenPos::Match(const char *szDoc, const char *szName, bool bPrefix)
{
    unsigned int nLen = nR - nL + 1;
    if (bPrefix && strlen(szName) < nLen)
        nLen = strlen(szName);
    return strncmp(&szDoc[nL], szName, nLen) == 0
        && (szName[nLen] == '\0' || strchr(" =/[", szName[nLen]));
}

// CMarkup::ResetPos: goes back to the start of the document.
void CMarkup::ResetPos()
{
    m_nLevel = m_iPosChild = m_iPos = 0;
}

// CMarkup::ReleasePos: gives the last element slot back.
unsigned int CMarkup::ReleasePos()
{
    --m_iPosFree;
    return 0;
}

// CMarkup::GetFreePos: takes the next free element slot, growing the array by half when full.
unsigned int CMarkup::GetFreePos()
{
    if (m_iPosFree == m_aPos.size())
        m_aPos.resize(m_iPosFree + m_iPosFree / 2);
    ++m_iPosFree;
    return m_iPosFree - 1;
}

// CMarkup::x_FindChar: moves n to the next c in the document.
bool CMarkup::x_FindChar(unsigned int &n, char c)
{
    unsigned int nLength = m_csDoc.size();
    while (n < nLength && m_csDoc[n] != c)
        ++n;
    if (n == nLength)
        return false;
    return true;
}

// CMarkup::x_FindToken: finds the next token at or after token.nNext.
bool CMarkup::x_FindToken(TokenPos &token)
{
    unsigned int nLength = m_csDoc.size();
    unsigned int nNext = token.nNext;
    static MagmaString csWhitespace(" \t\n\r");
    static MagmaString csSpecial("<>=\\/?!");

    while (nNext < nLength && csWhitespace.find(m_csDoc[nNext]) != MagmaString::npos)
        ++nNext;

    token.bIsString = false;
    if (nNext < nLength) {
        if (m_csDoc[nNext] == '"') {
            ++nNext;
            token.nL = nNext;
            x_FindChar(nNext, '"');
            token.nR = nNext - 1;
            if (nNext < nLength)
                ++nNext;
            token.bIsString = true;
        } else {
            token.nL = nNext;
            do {
                if (csSpecial.find(m_csDoc[nNext]) != MagmaString::npos)
                    break;
                if (csWhitespace.find(m_csDoc[nNext]) != MagmaString::npos)
                    break;
                ++nNext;
            } while (nNext < nLength);
            if (nNext == token.nL)
                ++nNext;
            token.nR = nNext - 1;
        }
    }
    token.nNext = nNext;
    if (nNext < nLength)
        return true;
    return false;
}

// CMarkup::x_GetToken: the text of a token.
MagmaString CMarkup::x_GetToken(const TokenPos &token)
{
    if (token.nL > token.nR)
        return "";
    return m_csDoc.substr(token.nL, token.nR - token.nL + (token.nR < m_csDoc.size() ? 1 : 0));
}

// CMarkup::x_GetTagName: the name of an element.
MagmaString CMarkup::x_GetTagName(unsigned int iPos)
{
    TokenPos token;
    token.nNext = m_aPos[iPos].nStartL + 1;
    if (!iPos || !x_FindToken(token))
        return "";
    return x_GetToken(token);
}

// CMarkup::x_ParseElem: parses one element and, by recursion, its children.
unsigned int CMarkup::x_ParseElem(unsigned int iPosParent)
{
    unsigned int iPos = GetFreePos();
    m_aPos[iPos].nStartL = m_aPos[iPosParent].nEndL;
    m_aPos[iPos].nNext = m_aPos[iPosParent].nStartR + 1;
    m_aPos[iPos].iElemParent = iPosParent;
    m_aPos[iPos].iElemChild = 0;
    m_aPos[iPos].iElemNext = 0;

    unsigned int nPos = m_aPos[iPosParent].nEndL;
    TokenPos token;
    MagmaString csName;
    while (csName.empty()) {
        m_aPos[iPos].nStartL = nPos;
        if (!x_FindChar(m_aPos[iPos].nStartL, '<'))
            return x_ParseError("Element tag not found");
        m_aPos[iPosParent].nEndL = m_aPos[iPos].nStartL;

        token.nNext = m_aPos[iPos].nStartL + 1;
        if (x_FindToken(token)) {
            if (token.bIsString)
                return x_ParseError("Tag starts with quote");

            // A declaration, comment or CDATA section has its own closing characters.
            const char *szEndOfTag = NULL;
            char cFirst = m_csDoc[token.nL];
            if (cFirst == '?') {
                szEndOfTag = "?>";
            } else if (cFirst == '!') {
                if (token.nL + 1 < m_csDoc.size()) {
                    char cSecond = m_csDoc[token.nL + 1];
                    if (cSecond == '[')
                        szEndOfTag = "]]>";
                    else if (cSecond == '-')
                        szEndOfTag = "-->";
                }
            } else if (cFirst != '/') {
                csName = x_GetToken(token);
            } else {
                return ReleasePos();
            }

            if (!szEndOfTag)
                szEndOfTag = ">";
            nPos = m_csDoc.find(szEndOfTag, token.nNext);
            if (nPos == MagmaString::npos)
                return x_ParseError("End of tag not found");
        } else {
            return x_ParseError("Abrupt end within tag");
        }
    }
    m_aPos[iPos].nStartR = nPos;

    if (m_csDoc[m_aPos[iPos].nStartR - 1] == '/') {
        // An empty element: its start tag is its end tag.
        m_aPos[iPos].nEndL = m_aPos[iPos].nStartR - 1;
        m_aPos[iPos].nEndR = m_aPos[iPos].nStartR;
    } else {
        unsigned int iInner = 0;
        m_aPos[iPos].nEndL = m_aPos[iPos].nStartR + 1;
        unsigned int iNewInner;
        while ((iNewInner = x_ParseElem(iPos)) > 0) {
            if (iInner)
                m_aPos[iInner].iElemNext = iNewInner;
            else
                m_aPos[iPos].iElemChild = iNewInner;
            iInner = iNewInner;
            m_aPos[iPos].nEndL = m_aPos[iInner].nEndR + 1;
        }
        if (iNewInner == (unsigned int)-1)
            return (unsigned int)-1;

        if (!x_FindChar(m_aPos[iPos].nEndL, '<'))
            return x_ParseError("End tag of %s element not found", csName.c_str());

        token.nNext = m_aPos[iPos].nEndL + 1;
        int nToken = 0;
        while (x_FindToken(token)) {
            ++nToken;
            if (!token.bIsString) {
                if (nToken == 1 && m_csDoc[token.nL] != '/')
                    return x_ParseError("Expecting end tag of element %s", csName.c_str());
                else if (nToken == 2 && !token.Match(m_csDoc.c_str(), csName.c_str(), false))
                    return x_ParseError("End tag does not correspond to %s", csName.c_str());
                else if (m_csDoc[token.nL] == '>')
                    break;
            }
        }
        if (token.nL > token.nR || nToken < 2)
            return x_ParseError("End tag not completed for element %s", csName.c_str());
        m_aPos[iPos].nEndR = token.nL;
    }

    m_aPos[iPos].nNext = m_aPos[iPos].nEndR;
    x_FindChar(m_aPos[iPos].nNext, '<');
    return iPos;
}

// CMarkup::x_GetData: the text of an element without children, plain or in a CDATA section.
MagmaString CMarkup::x_GetData(unsigned int iPos)
{
    if (!m_aPos[iPos].iElemChild && !m_aPos[iPos].IsEmptyElement()) {
        TokenPos token;
        token.nNext = m_aPos[iPos].nStartR + 1;
        if (x_FindToken(token) && m_csDoc[token.nL] == '<'
            && token.nL + 11 < m_aPos[iPos].nEndL
            && m_csDoc.compare(token.nL + 1, 8, "![CDATA[") == 0) {
            unsigned int nEndCData = m_csDoc.find("]]>", token.nNext);
            if (nEndCData != MagmaString::npos && nEndCData < m_aPos[iPos].nEndL)
                return m_csDoc.substr(token.nL + 9, nEndCData - token.nL - 9);
        }
        return x_TextFromDoc(m_aPos[iPos].nStartR + 1, m_aPos[iPos].nEndL - 1);
    }
    return "";
}

// CMarkup::x_FindElem: the next element of the given name after iPos, or under iPosParent.
unsigned int CMarkup::x_FindElem(unsigned int iPosParent, unsigned int iPos, const char *szName,
    bool bPrefix)
{
    if (iPos)
        iPos = m_aPos[iPos].iElemNext;
    else
        iPos = m_aPos[iPosParent].iElemChild;

    if (szName == NULL || !szName[0])
        return iPos;

    TokenPos token;
    while (iPos) {
        token.nNext = m_aPos[iPos].nStartL + 1;
        x_FindToken(token);
        if (token.Match(m_csDoc.c_str(), szName, bPrefix))
            return iPos;
        iPos = m_aPos[iPos].iElemNext;
    }
    return 0;
}

// CMarkup::FindElem: moves to the next element of the given name at the current level.
bool CMarkup::FindElem(const char *szName, bool bPrefix)
{
    if (m_aPos.size()) {
        unsigned int iPos = x_FindElem(m_aPos[m_iPos].iElemParent, m_iPos, szName, bPrefix);
        if (iPos) {
            m_iPos = iPos;
            m_iPosChild = 0;
            return true;
        }
    }
    return false;
}

// CMarkup::FindChildElem: moves to the next child of the given name.
bool CMarkup::FindChildElem(const char *szName, bool bPrefix)
{
    if (!m_iPos)
        FindElem();
    unsigned int iPosChild = x_FindElem(m_iPos, m_iPosChild, szName, bPrefix);
    if (iPosChild) {
        m_iPosChild = iPosChild;
        m_iPos = m_aPos[iPosChild].iElemParent;
        return true;
    }
    return false;
}

// CMarkup::IntoElem: makes the current child the current element.
bool CMarkup::IntoElem()
{
    if (!m_iPosChild)
        FindChildElem();
    if (m_iPosChild) {
        m_iPos = m_iPosChild;
        ++m_nLevel;
        m_iPosChild = 0;
        return true;
    }
    return false;
}

// CMarkup::OutOfElem: makes the current element the current child of its parent.
bool CMarkup::OutOfElem()
{
    if (m_iPos && m_aPos[m_iPos].iElemParent) {
        m_iPosChild = m_iPos;
        m_iPos = m_aPos[m_iPos].iElemParent;
        --m_nLevel;
        return true;
    }
    return false;
}

// CMarkup::x_ParseError: formats the error text and gives the element slot back.
unsigned int CMarkup::x_ParseError(const char *szError, const char *szName)
{
    if (szName) {
        char szFormat[300];
        sprintf(szFormat, szError, szName);
        m_csError = szFormat;
    } else {
        m_csError = szError;
    }
    ReleasePos();
    return (unsigned int)-1;
}

// CMarkup::SetDoc: replaces the document and parses it.
bool CMarkup::SetDoc(const char *szDoc)
{
    m_iPosFree = 1;
    ResetPos();
    m_mapSavedPos.clear();

    if (szDoc)
        m_csDoc = szDoc;
    else
        m_csDoc.erase();

    unsigned int nStartSize = m_csDoc.size() / 64 + 8;
    if (m_aPos.size() < nStartSize)
        m_aPos.resize(nStartSize);

    bool bWellFormed = false;
    if (m_csDoc.size()) {
        m_aPos[0].Clear();
        unsigned int iPos = x_ParseElem(0);
        if (iPos > 0) {
            m_aPos[0].iElemChild = iPos;
            bWellFormed = true;
        }
    }
    if (!bWellFormed) {
        m_aPos[0].Clear();
        m_iPosFree = 1;
    }
    ResetPos();
    return bWellFormed;
}
