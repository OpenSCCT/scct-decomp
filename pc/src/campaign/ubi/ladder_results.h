// ladder_results.h -- the answer to a ladder request of the ubi.com service

#ifndef CAMPAIGN_UBI_LADDER_RESULTS_H
#define CAMPAIGN_UBI_LADDER_RESULTS_H

#include "cl_extalloc.h"
#include "text_stl.h"

class clDataList;

class CLadderResults : public clExtalloc_Override_Baseclass {
public:
    // The values the members give back.
    enum Result {
        Done = 0,
        BadMessage = 1,
        NameTaken = 2,
        WrongCount = 3,
        NotANumber = 4,
        NoEntry = 5,
        NoSuchName = 6,
        Failed = 7
    };

    // One line of the ladder: values by name.
    class CLadderEntry : public clExtalloc_Override_Baseclass {
    public:
        CLadderEntry()
        {
        }

        int AddProperty( const clDataText& Name, const clDataText& Value );
        int GetNumber( const clDataText& Name, int* Value );
        int GetText( const clDataText& Name, clDataText& Value );

        ExtAlloc::map<clDataText, clDataText> Properties;
    };

    CLadderResults( int In8, int InId );
    CLadderResults( const CLadderResults& Other );
    CLadderResults& operator=( const CLadderResults& Other );

    static int Create( clDataList& Message, CLadderResults** Results );

    int AddProperty( const clDataText& Name, const clDataText& Value );
    int AddEntry( const ExtAlloc::vector<clDataText>& Values );
    int GetId() const;
    int Count() const;
    int Seek( unsigned int Index );
    int Next();
    bool IsAtEnd();
    int GetProperty( const clDataText& Name, clDataText& Value );
    int GetNumber( const clDataText& Name, int* Value );
    int GetText( const clDataText& Name, clDataText& Value );

    int unk_8;
    int Id;
    ExtAlloc::map<clDataText, clDataText> Properties;
    ExtAlloc::vector<CLadderEntry> Entries;
    ExtAlloc::vector<clDataText> Names;
    CLadderEntry* Current;
};

#endif
