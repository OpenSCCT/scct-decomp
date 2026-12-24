// markup.cpp -- the reader and writer of the XML files the menus are kept in
#include "markup.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace magma {

// CMarkup::TokenPos::Match: compares the token with a name, or with the start of one.
bool CMarkup::TokenPos::Match(const char *szDoc, const char *szName, bool bPrefix)
{
    unsigned int nLen = nR - nL + 1;
    if (bPrefix && strlen(szName) < nLen)
        nLen = strlen(szName);
    return strncmp(&szDoc[nL], szName, nLen) == 0 && (szName[nLen] == '\0' || strchr(" =/[", szName[nLen]));
}

// CMarkup::x_FindChar: moves n to the next c in the document.
bool CMarkup::x_FindChar(unsigned int &n, char c) const
{
    unsigned int nLength = m_csDoc.size();
    while (n < nLength && m_csDoc[n] != c)
        ++n;
    if (n == nLength)
        return false;
    return true;
}

// CMarkup::IsWellFormed: true when the document has a root element.
bool CMarkup::IsWellFormed()
{
    if (m_aPos.size() && m_aPos[0].iElemChild)
        return true;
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

// CMarkup::GetOffsets: where the current element stands in the document.
bool CMarkup::GetOffsets(int &nStart, int &nEnd) const
{
    if (m_iPos) {
        nStart = m_aPos[m_iPos].nStartL;
        nEnd = m_aPos[m_iPos].nEndR;
        return true;
    }
    return false;
}

// CMarkup::x_Adjust: moves the elements after a change of the document.
void CMarkup::x_Adjust(unsigned int iPos, int nShift)
{
    unsigned int iPosTop = m_aPos[iPos].iElemParent;
    while (iPos) {
        bool bPosTop = false;
        if (iPos == iPosTop) {
            iPosTop = m_aPos[iPos].iElemParent;
            bPosTop = true;
        }

        if (!bPosTop && m_aPos[iPos].iElemChild) {
            iPos = m_aPos[iPos].iElemChild;
        } else if (m_aPos[iPos].iElemNext) {
            iPos = m_aPos[iPos].iElemNext;
        } else {
            while ((iPos = m_aPos[iPos].iElemParent) != 0 && iPos != iPosTop) {
                if (m_aPos[iPos].iElemNext) {
                    iPos = m_aPos[iPos].iElemNext;
                    break;
                }
            }
        }

        // A parent's start does not move.
        if (iPos != iPosTop) {
            m_aPos[iPos].nStartL += nShift;
            m_aPos[iPos].nStartR += nShift;
        }
        m_aPos[iPos].nEndL += nShift;
        m_aPos[iPos].nEndR += nShift;
        m_aPos[iPos].nNext += nShift;
    }
}

// CMarkup::x_TextToDoc: writes the characters XML keeps for itself as entities.
String CMarkup::x_TextToDoc(const char *szText, bool bAttrib) const
{
    const char *szSpecial = bAttrib ? "<&>\'\"" : "<&>";
    const char *szSource = szText;
    String csText;
    unsigned int nLength = strlen(szText);
    csText.reserve(nLength + nLength / 10);
    char c = *szSource;
    while (c) {
        const char *szFound = strchr(szSpecial, c);
        if (szFound)
            csText += szEntityWritten[szFound - szSpecial];
        else
            csText += c;
        ++szSource;
        c = *szSource;
    }
    return csText;
}

// CMarkup::x_DocChange: replaces a part of the document.
void CMarkup::x_DocChange(int nLeft, int nReplace, const String &csInsert)
{
    if (m_csDoc.capacity() < m_csDoc.size() + csInsert.size() - nReplace)
        m_csDoc.reserve(m_csDoc.capacity() * 2);
    m_csDoc.replace(nLeft, nReplace, csInsert);
}

// CMarkup::x_RemoveElem: takes an element out of the document. Gives the one before it.
unsigned int CMarkup::x_RemoveElem(unsigned int iPos)
{
    unsigned int iPosParent = m_aPos[iPos].iElemParent;
    unsigned int iPosPrev = 0;
    unsigned int iPosCurrent = m_aPos[iPosParent].iElemChild;
    while (iPosCurrent != iPos) {
        iPosPrev = iPosCurrent;
        iPosCurrent = m_aPos[iPosCurrent].iElemNext;
    }
    if (iPosPrev)
        m_aPos[iPosPrev].iElemNext = m_aPos[iPos].iElemNext;
    else
        m_aPos[iPosParent].iElemChild = m_aPos[iPos].iElemNext;
    int nAfter = m_aPos[iPos].nNext;
    int nLength = nAfter - m_aPos[iPos].nStartL;
    String csEmpty;
    x_DocChange(m_aPos[iPos].nStartL, nLength, csEmpty);
    x_Adjust(iPos, -nLength);
    return iPosPrev;
}

// CMarkup::operator=: the saved places are not copied.
void CMarkup::operator=(const CMarkup &markup)
{
    m_iPos = markup.m_iPos;
    m_iPosChild = markup.m_iPosChild;
    m_iPosFree = markup.m_iPosFree;
    m_aPos = markup.m_aPos;
    m_nLevel = markup.m_nLevel;
    m_csDoc = markup.m_csDoc;
}

// CMarkup::RestorePos: goes back to a saved place.
bool CMarkup::RestorePos(const char *szPosName)
{
    if (szPosName) {
        SavedPosMap::iterator it;
        it = m_mapSavedPos.find(szPosName);
        if (it != m_mapSavedPos.end()) {
            SavedPos saved = it->second;
            m_iPos = saved.iPos;
            m_iPosChild = saved.iPosChild;
            m_nLevel = saved.nLevel;
            return true;
        }
    }
    return false;
}

// CMarkup::GetChildSubDoc: the text of the current child with all it holds.
String CMarkup::GetChildSubDoc() const
{
    if (m_iPosChild) {
        const ElemPos &pos = m_aPos[m_iPosChild];
        return String(m_csDoc, pos.nStartL, pos.nNext - pos.nStartL);
    }
    return "";
}

// CMarkup::GetSubDoc: the text of the current element with all it holds.
String CMarkup::GetSubDoc() const
{
    if (m_iPos) {
        const ElemPos &pos = m_aPos[m_iPos];
        return String(m_csDoc, pos.nStartL, pos.nNext - pos.nStartL);
    }
    return "";
}

// CMarkup::RemoveElem: takes the current element out of the document.
bool CMarkup::RemoveElem()
{
    if (m_iPos) {
        m_iPosChild = 0;
        m_iPos = x_RemoveElem(m_iPos);
        return true;
    }
    return false;
}

// CMarkup::RemoveChildElem: takes the current child out of the document.
bool CMarkup::RemoveChildElem()
{
    if (m_iPosChild) {
        m_iPosChild = x_RemoveElem(m_iPosChild);
        return true;
    }
    return false;
}

// CMarkup::GetFreePos: takes the next free element. When the array is full it grows by half.
unsigned int CMarkup::GetFreePos()
{
    if (m_iPosFree == m_aPos.size())
        m_aPos.resize(m_iPosFree + m_iPosFree / 2);
    ++m_iPosFree;
    return m_iPosFree - 1;
}

// CMarkup::x_ParseError: keeps the text of the error and gives the element back.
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

// CMarkup::x_FindToken: finds the next token at or after token.nNext.
bool CMarkup::x_FindToken(TokenPos &token) const
{
    unsigned int nLength = m_csDoc.size();
    unsigned int nNext = token.nNext;
    static String csWhitespace(" \t\n\r");
    static String csSpecial("<>=\\/?!");

    while (nNext < nLength && csWhitespace.find(m_csDoc[nNext]) != String::npos)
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
                if (csSpecial.find(m_csDoc[nNext]) != String::npos)
                    break;
                if (csWhitespace.find(m_csDoc[nNext]) != String::npos)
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
String CMarkup::x_GetToken(const TokenPos &token) const
{
    if (token.nL > token.nR)
        return "";
    return String(m_csDoc, token.nL, token.nR - token.nL + (token.nR < m_csDoc.size() ? 1 : 0));
}

// CMarkup::x_FindElem: the next element of the given name after iPos, or under iPosParent.
unsigned int CMarkup::x_FindElem(unsigned int iPosParent, unsigned int iPos, const char *szName, bool bPrefix) const
{
    if (iPos)
        iPos = m_aPos[iPos].iElemNext;
    else
        iPos = m_aPos[iPosParent].iElemChild;

    if (szName == 0 || !szName[0])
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

// CMarkup::x_GetTagName: the name of an element.
String CMarkup::x_GetTagName(unsigned int iPos) const
{
    TokenPos token;
    token.nNext = m_aPos[iPos].nStartL + 1;
    if (!iPos || !x_FindToken(token))
        return "";
    return x_GetToken(token);
}

// CMarkup::x_FindAttrib: moves the token to the value of an attribute, or without a name to the next name.
bool CMarkup::x_FindAttrib(TokenPos &token, const char *szAttrib, bool bPrefix) const
{
    int nFound = 0;
    for (int nToken = 0; x_FindToken(token); ++nToken) {
        if (!token.bIsString) {
            if (m_csDoc[token.nL] == '>' || m_csDoc[token.nL] == '/')
                break;
            if (m_csDoc[token.nL] != '=' && !nFound && nToken) {
                if (!szAttrib || !szAttrib[0])
                    return true;
                if (token.Match(m_csDoc.c_str(), szAttrib, bPrefix))
                    nFound = nToken;
            }
        } else if (nFound && nToken == nFound + 2) {
            return true;
        }
    }
    return false;
}

// CMarkup::x_SetAttrib: changes an attribute, or adds one. Gives the length of what was written.
int CMarkup::x_SetAttrib(unsigned int iPos, const char *szAttrib, const char *szValue)
{
    String csInsert;
    if (iPos) {
        TokenPos token;
        token.nNext = m_aPos[iPos].nStartL + 1;
        int nInsertAt;
        int nReplace = 0;
        if (x_FindAttrib(token, szAttrib, false)) {
            csInsert = x_TextToDoc(szValue, true);
            nInsertAt = token.nL;
            nReplace = token.nR - token.nL + 1;
        } else {
            String csValue = x_TextToDoc(szValue, true);
            csInsert = " ";
            csInsert += szAttrib;
            csInsert += "=\"";
            csInsert += csValue;
            csInsert += "\"";
            nInsertAt = m_aPos[iPos].nStartR - (m_aPos[iPos].IsEmptyElement() ? 1 : 0);
        }
        x_DocChange(nInsertAt, nReplace, csInsert);
        int nAdjust = csInsert.size() - nReplace;
        m_aPos[iPos].nStartR += nAdjust;
        m_aPos[iPos].nEndL += nAdjust;
        m_aPos[iPos].nEndR += nAdjust;
        m_aPos[iPos].nNext += nAdjust;
        x_Adjust(iPos, nAdjust);
    }
    return csInsert.size();
}

// CMarkup::x_SetData: changes the text of an element without children, as it is or in a CDATA section.
bool CMarkup::x_SetData(unsigned int iPos, const char *szData, int nCDATA)
{
    ElemPos &elem = m_aPos[iPos];
    if (!iPos || elem.iElemChild)
        return false;

    String csInsert;
    if (nCDATA && !strstr(szData, "]]>")) {
        csInsert = "<![CDATA[]]>";
        csInsert.insert(9, szData);
    } else {
        csInsert = x_TextToDoc(szData, false);
    }

    int nInsertAt;
    int nReplace;
    if (elem.IsEmptyElement()) {
        nInsertAt = elem.nEndL;
        nReplace = 1;
        String csTagName = x_GetTagName(iPos);
        elem.nStartR -= 1;
        elem.nEndL -= 1 + csTagName.size();
        String csElem;
        csElem = ">";
        csElem += csInsert;
        csElem += "</";
        csElem += csTagName;
        csInsert = csElem;
    } else {
        nInsertAt = elem.nStartR + 1;
        nReplace = elem.nEndL - elem.nStartR - 1;
    }
    x_DocChange(nInsertAt, nReplace, csInsert);
    int nAdjust = csInsert.size() - nReplace;
    x_Adjust(iPos, nAdjust);
    elem.nEndL += nAdjust;
    elem.nEndR += nAdjust;
    elem.nNext += nAdjust;
    return true;
}

// CMarkup::x_TextFromDoc: the text between two places with its entities read.
String CMarkup::x_TextFromDoc(unsigned int nLeft, unsigned int nRight) const
{
    String csText("");
    csText.reserve(nRight - nLeft + 1);
    const char *szDoc = m_csDoc.c_str();
    unsigned int nChar = nLeft;
    const char *szChar = &szDoc[nChar];
    char cChar = *szChar;
    while (nChar <= nRight) {
        if (cChar == '&') {
            for (int i = 0; i < 5; ++i) {
                if (nChar <= nRight - nEntityLengths[i]
                    && strncmp(szEntityNames[i], szChar + 1, nEntityLengths[i]) == 0) {
                    cChar = szEntityChars[i];
                    nChar += nEntityLengths[i];
                    break;
                }
            }
        }
        csText += cChar;
        ++nChar;
        szChar = &szDoc[nChar];
        cChar = *szChar;
    }
    return csText;
}

// CMarkup::x_AddElem: adds an element after another, or as the first of its parent.
unsigned int CMarkup::x_AddElem(unsigned int iPosParent, unsigned int iPosBefore, const char *szName,
    const char *szData)
{
    unsigned int iPos = GetFreePos();
    bool bEmptyParent = false;
    if (iPosBefore) {
        m_aPos[iPos].nStartL = m_aPos[iPosBefore].nNext;
    } else if (m_aPos[iPosParent].iElemChild) {
        m_aPos[iPos].nStartL = m_aPos[m_aPos[iPosParent].iElemChild].nStartL;
    } else if (m_aPos[iPosParent].IsEmptyElement()) {
        m_aPos[iPos].nStartL = m_aPos[iPosParent].nStartR + 2;
        bEmptyParent = true;
    } else {
        m_aPos[iPos].nStartL = m_aPos[iPosParent].nEndL;
    }

    m_aPos[iPos].iElemParent = iPosParent;
    m_aPos[iPos].iElemChild = 0;
    if (iPosBefore) {
        m_aPos[iPos].iElemNext = m_aPos[iPosBefore].iElemNext;
        m_aPos[iPosBefore].iElemNext = iPos;
    } else {
        m_aPos[iPos].iElemNext = m_aPos[iPosParent].iElemChild;
        m_aPos[iPosParent].iElemChild = iPos;
    }

    String csInsert;
    int nLenName = strlen(szName);
    int nLenValue = szData ? strlen(szData) : 0;
    if (!nLenValue) {
        csInsert = "<";
        csInsert += szName;
        csInsert += "/>\r\n";
        m_aPos[iPos].nStartR = m_aPos[iPos].nStartL + nLenName + 2;
        m_aPos[iPos].nEndL = m_aPos[iPos].nStartR - 1;
        m_aPos[iPos].nEndR = m_aPos[iPos].nEndL + 1;
        m_aPos[iPos].nNext = m_aPos[iPos].nEndR + 3;
    } else {
        String csValue = x_TextToDoc(szData, false);
        nLenValue = csValue.size();
        csInsert = "<";
        csInsert += szName;
        csInsert += ">";
        csInsert += csValue;
        csInsert += "</";
        csInsert += szName;
        csInsert += ">\r\n";
        m_aPos[iPos].nStartR = m_aPos[iPos].nStartL + nLenName + 1;
        m_aPos[iPos].nEndL = m_aPos[iPos].nStartR + nLenValue + 1;
        m_aPos[iPos].nEndR = m_aPos[iPos].nEndL + nLenName + 2;
        m_aPos[iPos].nNext = m_aPos[iPos].nEndR + 3;
    }

    int nReplace = 0;
    int nInsertAt = m_aPos[iPos].nStartL;
    if (bEmptyParent) {
        String csParentTagName = x_GetTagName(iPosParent);
        String csElem;
        csElem = ">\r\n";
        csElem += csInsert;
        csElem += "</";
        csElem += csParentTagName;
        csInsert = csElem;
        nInsertAt -= 3;
        nReplace = 1;
        m_aPos[iPosParent].nStartR -= 1;
        m_aPos[iPosParent].nEndL -= 1 + csParentTagName.size();
    }
    x_DocChange(nInsertAt, nReplace, csInsert);
    x_Adjust(iPos, csInsert.size() - nReplace);
    return iPos;
}

// CMarkup::x_AddAttrib: adds an attribute. Gives the length of what was written.
int CMarkup::x_AddAttrib(unsigned int iPos, const char *szAttrib, const char *szValue)
{
    String csInsert;
    if (iPos) {
        String csValue = x_TextToDoc(szValue, true);
        csInsert = " ";
        csInsert += szAttrib;
        csInsert += "=\"";
        csInsert += csValue;
        csInsert += "\"";
        int nInsertAt = m_aPos[iPos].nStartR - (m_aPos[iPos].IsEmptyElement() ? 1 : 0);
        x_DocChange(nInsertAt, 0, csInsert);
        int nLength = csInsert.size();
        m_aPos[iPos].nStartR += nLength;
        m_aPos[iPos].nEndL += nLength;
        m_aPos[iPos].nEndR += nLength;
        m_aPos[iPos].nNext += nLength;
        x_Adjust(iPos, nLength);
    }
    return csInsert.size();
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

// CMarkup::GetAttribName: the name of an attribute of the current element by its number.
String CMarkup::GetAttribName(int n) const
{
    TokenPos token;
    token.nNext = m_aPos[m_iPos].nStartL + 1;
    for (int nAttrib = 0; nAttrib <= n; ++nAttrib) {
        if (!x_FindAttrib(token, 0, false))
            return "";
    }
    return x_GetToken(token);
}

// CMarkup::AddElem: adds an element after the current one and moves to it.
bool CMarkup::AddElem(const char *szName, const char *szData)
{
    unsigned int iPosParent = m_iPos ? m_aPos[m_iPos].iElemParent : 0;
    m_iPosChild = 0;
    if (!iPosParent) {
        if (IsWellFormed())
            return false;
        m_csDoc.erase();
    }
    m_iPos = x_AddElem(iPosParent, m_iPos, szName, szData);
    return true;
}

// CMarkup::AddChildElem: adds a child after the current one, or as the last.
bool CMarkup::AddChildElem(const char *szName, const char *szData)
{
    if (!m_iPos)
        return false;
    unsigned int iPosChild = m_aPos[m_iPos].iElemChild;
    if (!m_iPosChild && iPosChild) {
        m_iPosChild = iPosChild;
        while ((iPosChild = m_aPos[iPosChild].iElemNext) != 0)
            m_iPosChild = iPosChild;
    }
    m_iPosChild = x_AddElem(m_iPos, m_iPosChild, szName, szData);
    return true;
}

// CMarkup::InsertChildElem: adds a child in front of the current one, or as the first.
bool CMarkup::InsertChildElem(const char *szName, const char *szData)
{
    if (!m_iPos)
        return false;
    unsigned int iPosBefore = m_aPos[m_iPos].iElemChild;
    if (m_iPosChild && iPosBefore != m_iPosChild) {
        while (m_aPos[iPosBefore].iElemNext != m_iPosChild)
            iPosBefore = m_aPos[iPosBefore].iElemNext;
        m_iPosChild = x_AddElem(m_iPos, iPosBefore, szName, szData);
    } else {
        m_iPosChild = x_AddElem(m_iPos, 0, szName, szData);
    }
    return true;
}

// CMarkup::AddAttrib: adds an attribute to the current element.
bool CMarkup::AddAttrib(const char *szAttrib, const char *szValue)
{
    if (m_iPos) {
        x_AddAttrib(m_iPos, szAttrib, szValue);
        return true;
    }
    return false;
}

// CMarkup::AddChildAttrib: adds an attribute to the current child.
bool CMarkup::AddChildAttrib(const char *szAttrib, const char *szValue)
{
    if (m_iPosChild) {
        x_AddAttrib(m_iPosChild, szAttrib, szValue);
        return true;
    }
    return false;
}

// CMarkup::SetAttrib: changes an attribute of the current element.
bool CMarkup::SetAttrib(const char *szAttrib, const char *szValue)
{
    if (m_iPos) {
        x_SetAttrib(m_iPos, szAttrib, szValue);
        return true;
    }
    return false;
}

// CMarkup::SetChildAttrib: changes an attribute of the current child.
bool CMarkup::SetChildAttrib(const char *szAttrib, const char *szValue)
{
    if (m_iPosChild) {
        x_SetAttrib(m_iPosChild, szAttrib, szValue);
        return true;
    }
    return false;
}

// CMarkup::x_ParseElem: reads one element and, by calling itself, its children.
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
    String csName;
    while (csName.empty()) {
        m_aPos[iPos].nStartL = nPos;
        if (!x_FindChar(m_aPos[iPos].nStartL, '<'))
            return x_ParseError("Element tag not found");
        m_aPos[iPosParent].nEndL = m_aPos[iPos].nStartL;

        token.nNext = m_aPos[iPos].nStartL + 1;
        const char *szEndOfTag = 0;
        if (x_FindToken(token)) {
            if (token.bIsString)
                return x_ParseError("Tag starts with quote");

            // A declaration, comment or CDATA section has its own closing characters.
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
        } else {
            return x_ParseError("Abrupt end within tag");
        }

        if (!szEndOfTag)
            szEndOfTag = ">";
        nPos = m_csDoc.find(szEndOfTag, token.nNext);
        if (nPos == String::npos)
            return x_ParseError("End of tag not found");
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

// CMarkup::x_GetAttrib: the value of an attribute.
String CMarkup::x_GetAttrib(unsigned int iPos, const char *szAttrib, bool bPrefix) const
{
    TokenPos token;
    if (m_aPos.size() > 0) {
        token.nNext = m_aPos[iPos].nStartL + 1;
        if (szAttrib && x_FindAttrib(token, szAttrib, bPrefix))
            return x_TextFromDoc(token.nL, token.nR - (token.nR < m_csDoc.size() ? 0 : 1));
    }
    return "";
}

// CMarkup::x_GetData: the text of an element without children, plain or in a CDATA section.
String CMarkup::x_GetData(unsigned int iPos) const
{
    if (!m_aPos[iPos].iElemChild && !m_aPos[iPos].IsEmptyElement()) {
        TokenPos token;
        token.nNext = m_aPos[iPos].nStartR + 1;
        if (x_FindToken(token) && m_csDoc[token.nL] == '<' && token.nL + 11 < m_aPos[iPos].nEndL
            && m_csDoc.compare(token.nL + 1, 8, "![CDATA[") == 0) {
            unsigned int nEndCData = m_csDoc.find("]]>", token.nNext);
            if (nEndCData != String::npos && nEndCData < m_aPos[iPos].nEndL)
                return m_csDoc.substr(token.nL + 9, nEndCData - token.nL - 9);
        }
        return x_TextFromDoc(m_aPos[iPos].nStartR + 1, m_aPos[iPos].nEndL - 1);
    }
    return "";
}

// CMarkup::x_AddSubDoc: adds the root element of another document after an element, or as the first of its parent.
unsigned int CMarkup::x_AddSubDoc(unsigned int iPosParent, unsigned int iPosBefore, const char *szSubDoc)
{
    unsigned int nEndLBefore = m_aPos[iPosParent].nEndL;
    unsigned int iPosFreeBefore = m_iPosFree;

    // Leaves out the declaration of the other document.
    const char *szStart = szSubDoc;
    while (*szStart && *szStart != '<')
        ++szStart;
    if (*szStart != '<')
        return 0;
    if (szStart[1] == '?') {
        while (*szStart && *szStart != '>')
            ++szStart;
        if (*szStart != '>')
            return 0;
        --szStart;
        if (*szStart == '?') {
            while (*szStart && *szStart != '<')
                ++szStart;
            if (*szStart != '<')
                return 0;
        } else {
            szStart = szSubDoc;
        }
    }

    String csInsert(szStart);
    bool bEmptyParent = false;
    if (iPosBefore)
        m_aPos[iPosParent].nEndL = m_aPos[iPosBefore].nNext;
    else if (m_aPos[iPosParent].iElemChild)
        m_aPos[iPosParent].nEndL = m_aPos[m_aPos[iPosParent].iElemChild].nStartL;
    else if (m_aPos[iPosParent].IsEmptyElement())
        bEmptyParent = true;

    int nInsertAt = m_aPos[iPosParent].nEndL;
    int nReplace = 0;
    String csParentTagName;
    if (bEmptyParent) {
        csParentTagName = x_GetTagName(iPosParent);
        String csElem;
        csElem = ">\r\n";
        csElem += csInsert;
        csElem += "</";
        csElem += csParentTagName;
        csInsert = csElem;
        m_aPos[iPosParent].nEndL = m_aPos[iPosParent].nStartR + 2;
        nInsertAt = m_aPos[iPosParent].nStartR - 1;
        nReplace = 1;
    }
    x_DocChange(nInsertAt, nReplace, csInsert);

    unsigned int iPos = x_ParseElem(iPosParent);
    m_aPos[iPosParent].nEndL = nEndLBefore;
    if (iPos <= 0) {
        String csReplaced = bEmptyParent ? "/" : "";
        x_DocChange(nInsertAt, csInsert.size(), csReplaced);
        m_iPosFree = iPosFreeBefore;
        iPos = 0;
    } else {
        m_aPos[iPos].iElemParent = iPosParent;
        if (iPosBefore) {
            m_aPos[iPos].iElemNext = m_aPos[iPosBefore].iElemNext;
            m_aPos[iPosBefore].iElemNext = iPos;
        } else {
            m_aPos[iPos].iElemNext = m_aPos[iPosParent].iElemChild;
            m_aPos[iPosParent].iElemChild = iPos;
        }
        if (bEmptyParent) {
            m_aPos[iPosParent].nStartR -= 1;
            m_aPos[iPosParent].nEndL -= 1 + csParentTagName.size();
        }

        // The children stand where they are read already.
        unsigned int iElemChild = m_aPos[iPos].iElemChild;
        m_aPos[iPos].iElemChild = 0;
        x_Adjust(iPos, csInsert.size() - nReplace);
        m_aPos[iPos].iElemChild = iElemChild;
    }
    return iPos;
}

// CMarkup::SetDoc: replaces the document and reads it.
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

// CMarkup::FindElemByAttrib: moves to the next element with an attribute, of the given value or of any.
bool CMarkup::FindElemByAttrib(const char *szAttrib, const char *szValue, bool bPrefix)
{
    bool bFound = false;
    bool bEnd = false;
    unsigned int iPos = m_iPos;
    if (m_aPos.size()) {
        while (!bFound && !bEnd) {
            iPos = x_FindElem(m_aPos[iPos].iElemParent, iPos, 0, false);
            if (iPos) {
                String csValue;
                csValue = x_GetAttrib(iPos, szAttrib, bPrefix);
                if (csValue.size() && (!szValue || csValue == szValue))
                    bFound = true;
            } else {
                bEnd = true;
            }
        }
        if (bFound) {
            m_iPos = iPos;
            m_iPosChild = 0;
        }
    }
    return bFound;
}

// CMarkup::FindChildElemByAttrib: moves to the next child with an attribute, of the given value or of any.
bool CMarkup::FindChildElemByAttrib(const char *szAttrib, const char *szValue, bool bPrefix)
{
    unsigned int iPos = m_iPosChild;
    bool bFound = false;
    bool bEnd = false;
    if (!m_iPos)
        FindElem();
    while (!bFound && !bEnd) {
        iPos = x_FindElem(m_iPos, iPos, 0, false);
        if (iPos) {
            String csValue;
            csValue = x_GetAttrib(iPos, szAttrib, bPrefix);
            if (csValue.size() && (!szValue || csValue == szValue))
                bFound = true;
        } else {
            bEnd = true;
        }
    }
    if (bFound) {
        m_iPosChild = iPos;
        m_iPos = m_aPos[iPos].iElemParent;
    }
    return bFound;
}

// CMarkup::AddAttrib: adds a number to the current element.
bool CMarkup::AddAttrib(const char *szAttrib, int nValue)
{
    char szValue[25];
    _itoa(nValue, szValue, 10);
    return AddAttrib(szAttrib, szValue);
}

// CMarkup::AddChildAttrib: adds a number to the current child.
bool CMarkup::AddChildAttrib(const char *szAttrib, int nValue)
{
    char szValue[25];
    _itoa(nValue, szValue, 10);
    return AddChildAttrib(szAttrib, szValue);
}

// CMarkup::AddChildSubDoc: adds another document after the current child, or as the last.
bool CMarkup::AddChildSubDoc(const char *szSubDoc)
{
    if (!m_iPos)
        return false;
    unsigned int iPosBefore = m_iPosChild;
    unsigned int iPosChild = m_aPos[m_iPos].iElemChild;
    if (!iPosBefore && iPosChild) {
        iPosBefore = iPosChild;
        while ((iPosChild = m_aPos[iPosBefore].iElemNext) != 0)
            iPosBefore = iPosChild;
    }
    unsigned int iPos = x_AddSubDoc(m_iPos, iPosBefore, szSubDoc);
    if (!iPos)
        return false;
    m_iPosChild = iPos;
    return true;
}

// CMarkup::InsertChildSubDoc: adds another document in front of the current child, or as the first.
bool CMarkup::InsertChildSubDoc(const char *szSubDoc)
{
    if (!m_iPos)
        return false;
    unsigned int iPosBefore = m_aPos[m_iPos].iElemChild;
    if (m_iPosChild && iPosBefore != m_iPosChild) {
        while (m_aPos[iPosBefore].iElemNext != m_iPosChild)
            iPosBefore = m_aPos[iPosBefore].iElemNext;
    } else {
        iPosBefore = 0;
    }
    unsigned int iPos = x_AddSubDoc(m_iPos, iPosBefore, szSubDoc);
    if (!iPos)
        return false;
    m_iPosChild = iPos;
    return true;
}

// CMarkup::SetAttrib: changes a number of the current element.
bool CMarkup::SetAttrib(const char *szAttrib, int nValue)
{
    char szValue[25];
    _itoa(nValue, szValue, 10);
    return SetAttrib(szAttrib, szValue);
}

// CMarkup::SetChildAttrib: changes a number of the current child.
bool CMarkup::SetChildAttrib(const char *szAttrib, int nValue)
{
    char szValue[25];
    _itoa(nValue, szValue, 10);
    return SetChildAttrib(szAttrib, szValue);
}

// CMarkup::SavePos: keeps the current place under a name.
bool CMarkup::SavePos(const char *szPosName)
{
    if (m_iPos && szPosName) {
        SavedPos saved;
        saved.iPos = m_iPos;
        saved.iPosChild = m_iPosChild;
        saved.nLevel = m_nLevel;
        m_mapSavedPos[szPosName] = saved;
        return true;
    }
    return false;
}

} // namespace magma
