// versus_ubi_data_serialize_list.cpp -- how the ubi.com library writes a list of data as bytes

#include "versus_ubi_data_list.h"
#include "versus_ubi_data_serialize.h"

// clDataSerialize::SaveList: writes one piece of data after another, a nested list between its
// two marks, and stops at the first one that cannot be written.
bool clDataSerialize::SaveList( const clDataList* List, clDataBin* Target )
{
    bool bFailed = false;
    clDataList::const_iterator Last = List->end();
    clDataList::const_iterator Position = List->begin();

    while ( !bFailed && Position != Last ) {
        const clData* Value = *Position;

        switch ( Value->GetKind() ) {
        case clData::List:
            Target->push_back( ListBegin );
            bFailed = !SaveList( (const clDataList*)Value, Target );
            Target->push_back( ListEnd );
            Position++;
            break;
        case clData::String:
            bFailed = !SaveText( (const clDataStr*)Value, Target );
            Position++;
            break;
        case clData::StringReference:
            bFailed = !SaveTextReference( (const clDataStrRef*)Value, Target );
            Position++;
            break;
        case clData::Long:
            bFailed = !SaveLong( (const clDataLong*)Value, Target );
            Position++;
            break;
        case clData::Binary:
            bFailed = !SaveBinary( (const clDataBin*)Value, Target );
            Position++;
            break;
        case clData::Reference:
            Value = ( (const clDataRef*)Value )->GetTarget();
            bFailed = !SaveData( Value, Target );
            Position++;
            break;
        default:
            bFailed = true;
            break;
        }
    }
    return bFailed ? false : true;
}
