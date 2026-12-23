#ifndef VERSUS_UBI_MARKUP_H
#define VERSUS_UBI_MARKUP_H

#include "../magma/heap.h"

// CMarkup: the XML parser the Magma library reads .mgm files with. The layout is retail's; the
// class and member names follow the parser's well known interface, no retail string holds them.
class CMarkup {
public:
    // The constructor is defined inline where a parser is made, the destructor in its own file.
    CMarkup();
    virtual ~CMarkup();

    bool SetDoc(const char *szDoc);
    bool FindElem(const char *szName = NULL, bool bPrefix = false);
    bool FindChildElem(const char *szName = NULL, bool bPrefix = false);
    bool IntoElem();
    bool OutOfElem();
    MagmaString GetChildTagName() { return x_GetTagName(m_iPosChild); }
    MagmaString GetChildData() { return x_GetData(m_iPosChild); }

protected:
    // One element: byte positions in the document and links to its neighbours.
    struct ElemPos {
        ElemPos() { Clear(); }
        ElemPos(const ElemPos &Pos) { *this = Pos; }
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
        bool IsEmptyElement() const { return nStartR == nEndL + 1; }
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
        TokenPos()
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
        unsigned int iPosParent;
        unsigned int iPos;
        unsigned int iPosChild;
    };

    typedef std::map<MagmaString, SavedPos, std::less<MagmaString>,
        MagmaAllocator<std::pair<const MagmaString, SavedPos> > > SavedPosMap;

    void ResetPos();
    unsigned int GetFreePos();
    unsigned int ReleasePos();
    unsigned int x_FindElem(unsigned int iPosParent, unsigned int iPos, const char *szName,
        bool bPrefix);
    unsigned int x_ParseElem(unsigned int iPosParent);
    unsigned int x_ParseError(const char *szError, const char *szName = NULL);
    bool x_FindChar(unsigned int &n, char c);
    bool x_FindToken(TokenPos &token);
    MagmaString x_GetToken(const TokenPos &token);
    MagmaString x_GetTagName(unsigned int iPos);
    MagmaString x_GetData(unsigned int iPos);
    MagmaString x_TextFromDoc(unsigned int nLeft, unsigned int nRight);

    MagmaString m_csDoc;
    int m_nLevel;
    MagmaString m_csError;
    int unk_40;
    std::vector<ElemPos, MagmaAllocator<ElemPos> > m_aPos;
    unsigned int m_iPos;
    unsigned int m_iPosChild;
    unsigned int m_iPosFree;
    SavedPosMap m_mapSavedPos;
};

// The five entities x_TextFromDoc decodes, kept in the image's data: what each stands for
// ("<&>'\""), its name without the ampersand ("lt;", "amp;", "gt;", "apos;", "quot;") and the
// length of that name (3, 4, 3, 5, 5).
extern const char *szEntityChars;
extern const char *szEntityNames[5];
extern int nEntityLengths[5];

#endif
