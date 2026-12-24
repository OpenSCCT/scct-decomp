// markup.h -- the reader and writer of the XML files the menus are kept in
//
// The class, its members and their Hungarian names follow the Versus copy of this parser. No retail string holds
// them. What the bodies do names the functions that only this program has.
#ifndef CAMPAIGN_MAGMA_MARKUP_H
#define CAMPAIGN_MAGMA_MARKUP_H

#include "allocator.h"
#include <map>
#include <vector>

namespace magma {

// Holds a document and a place in it: a current element, and a current child of that. Vtable at VA 0x1113b30c.
class CMarkup {
public:
    CMarkup() { SetDoc(0); }
    CMarkup(const char *szDoc) { SetDoc(szDoc); }
    CMarkup(const CMarkup &markup) { *this = markup; }
    void operator=(const CMarkup &markup);
    virtual ~CMarkup() {}

    bool SetDoc(const char *szDoc);
    const char *GetDoc() const { return m_csDoc.c_str(); }
    bool IsWellFormed();
    bool GetOffsets(int &nStart, int &nEnd) const;

    bool FindElem(const char *szName = 0, bool bPrefix = false);
    bool FindChildElem(const char *szName = 0, bool bPrefix = false);
    bool FindElemByAttrib(const char *szAttrib, const char *szValue, bool bPrefix);
    bool FindChildElemByAttrib(const char *szAttrib, const char *szValue, bool bPrefix);
    bool IntoElem();
    bool OutOfElem();
    void ResetChildPos() { m_iPosChild = 0; }

    String GetTagName() const { return x_GetTagName(m_iPos); }
    String GetChildTagName() const { return x_GetTagName(m_iPosChild); }
    String GetData() const { return x_GetData(m_iPos); }
    String GetChildData() const { return x_GetData(m_iPosChild); }
    String GetAttribName(int n) const;
    String GetSubDoc() const;
    String GetChildSubDoc() const;

    bool SavePos(const char *szPosName);
    bool RestorePos(const char *szPosName);

    bool AddElem(const char *szName, const char *szData);
    bool AddChildElem(const char *szName, const char *szData);
    bool InsertChildElem(const char *szName, const char *szData);
    bool AddChildSubDoc(const char *szSubDoc);
    bool InsertChildSubDoc(const char *szSubDoc);
    bool AddAttrib(const char *szAttrib, const char *szValue);
    bool AddAttrib(const char *szAttrib, int nValue);
    bool AddChildAttrib(const char *szAttrib, const char *szValue);
    bool AddChildAttrib(const char *szAttrib, int nValue);
    bool SetAttrib(const char *szAttrib, const char *szValue);
    bool SetAttrib(const char *szAttrib, int nValue);
    bool SetChildAttrib(const char *szAttrib, const char *szValue);
    bool SetChildAttrib(const char *szAttrib, int nValue);
    bool RemoveElem();
    bool RemoveChildElem();

protected:
    // One element: places in the document, and the elements next to it.
    struct ElemPos {
        ElemPos() { Clear(); }
        ElemPos(const ElemPos &pos) { *this = pos; }
        bool IsEmptyElement() const { return nStartR == nEndL + 1; }
        void Clear()
        {
            nStartL = 0;
            nStartR = 0;
            nEndL = 0;
            nEndR = 0;
            nNext = 0;
            iElemParent = 0;
            iElemChild = 0;
            iElemNext = 0;
        }

        unsigned int nStartL;
        unsigned int nStartR;
        unsigned int nEndL;
        unsigned int nEndR;
        unsigned int nNext;
        unsigned int iElemParent;
        unsigned int iElemChild;
        unsigned int iElemNext;
    };

    // One token inside a tag.
    struct TokenPos {
        TokenPos() { Clear(); }
        bool IsValid() const { return nL <= nR; }
        void Clear()
        {
            nL = 0;
            nR = 0;
            bIsString = false;
        }
        bool Match(const char *szDoc, const char *szName, bool bPrefix);

        unsigned int nL;
        unsigned int nR;
        unsigned int nNext;
        bool bIsString;
    };

    struct SavedPos {
        unsigned int iPos;
        unsigned int iPosChild;
        int nLevel;
    };

    typedef std::map<String, SavedPos, std::less<String>, Allocator<std::pair<const String, SavedPos> > > SavedPosMap;

    void ResetPos() { m_nLevel = m_iPosChild = m_iPos = 0; }
    unsigned int ReleasePos()
    {
        --m_iPosFree;
        return 0;
    }
    unsigned int GetFreePos();

    unsigned int x_FindElem(unsigned int iPosParent, unsigned int iPos, const char *szName, bool bPrefix) const;
    unsigned int x_ParseElem(unsigned int iPosParent);
    unsigned int x_ParseError(const char *szError, const char *szName = 0);
    bool x_FindChar(unsigned int &n, char c) const;
    bool x_FindToken(TokenPos &token) const;
    bool x_FindAttrib(TokenPos &token, const char *szAttrib, bool bPrefix) const;
    String x_GetToken(const TokenPos &token) const;
    String x_GetTagName(unsigned int iPos) const;
    String x_GetData(unsigned int iPos) const;
    String x_GetAttrib(unsigned int iPos, const char *szAttrib, bool bPrefix) const;
    String x_TextToDoc(const char *szText, bool bAttrib) const;
    String x_TextFromDoc(unsigned int nLeft, unsigned int nRight) const;
    unsigned int x_AddElem(unsigned int iPosParent, unsigned int iPosBefore, const char *szName, const char *szData);
    unsigned int x_AddSubDoc(unsigned int iPosParent, unsigned int iPosBefore, const char *szSubDoc);
    unsigned int x_RemoveElem(unsigned int iPos);
    int x_AddAttrib(unsigned int iPos, const char *szAttrib, const char *szValue);
    int x_SetAttrib(unsigned int iPos, const char *szAttrib, const char *szValue);
    bool x_SetData(unsigned int iPos, const char *szData, int nCDATA);
    void x_DocChange(int nLeft, int nReplace, const String &csInsert);
    void x_Adjust(unsigned int iPos, int nShift);

    String m_csDoc;
    int m_nLevel;
    String m_csError;
    int unk_40;
    std::vector<ElemPos, Allocator<ElemPos> > m_aPos;
    unsigned int m_iPos;
    unsigned int m_iPosChild;
    unsigned int m_iPosFree;
    SavedPosMap m_mapSavedPos;
};

// The entities of the document: the characters, what each is written as, and the same without the ampersand with
// its length.
extern const char *szEntityWritten[5];
extern const char *szEntityChars;
extern const char *szEntityNames[5];
extern unsigned int nEntityLengths[5];

} // namespace magma

#endif // CAMPAIGN_MAGMA_MARKUP_H
