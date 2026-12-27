// data_list_assign.cpp -- the ubi.com library's list of data: taking over another list

#include "data_list.h"
#include "data_serialize.h"
#include "../lib/stlport/vector_members.h"
#include <stdio.h>
#include <string.h>

// clDataList::Assign: copies every piece of data of another list, in place of what the list held.
void clDataList::Assign( const clDataList& Other )
{
    clData* Item = 0;
    const_iterator Position = Other.begin();

    if ( &Other != this ) {
        RemoveAll();
        for ( ; Position != Other.end(); Position++, Item = 0 ) {
            switch ( ( *Position )->GetKind() ) {
            case String:
                Item = new clDataStr( *(const clDataStr*)*Position );
                break;
            case Binary:
                Item = new clDataBin( *(const clDataBin*)*Position );
                break;
            case List:
                Item = new clDataList( *(const clDataList*)*Position );
                break;
            case Long:
                Item = new clDataLong( *(const clDataLong*)*Position );
                break;
            case StringReference:
                Item = new clDataStrRef( *(const clDataStrRef*)*Position );
                break;
            case Reference:
                Item = new clDataRef( *(const clDataRef*)*Position );
                break;
            }
            if ( Item ) {
                push_back( Item );
            }
        }
    }
}

// clDataList::Add: adds a text of one character.
void clDataList::Add( char Character )
{
    clDataStr* Created = new clDataStr;

    *Created = Character;
    push_back( Created );
}
