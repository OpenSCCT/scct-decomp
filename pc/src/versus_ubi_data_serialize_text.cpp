// versus_ubi_data_serialize_text.cpp -- how the ubi.com library reads a text back from bytes
//
// In a file of its own: VC6 lays the function out otherwise when another function of the file
// has already compiled the constructors it expands.
#include "versus_ubi_data_list.h"
#include "versus_ubi_data_serialize.h"

// clDataSerialize::LoadText: reads up to the closing zero; false when the bytes end before it.
// What was read is added to the list either way.
bool clDataSerialize::LoadText( const clDataBin* Source, const char** Position,
    clDataList* Target )
{
    const char* Last = Source->end();
    clDataStr* Value = new clDataStr;
    clDataText* Text = Value;

    while ( *Position != Last ) {
        char Letter = *( *Position )++;

        if ( Letter == '\0' ) {
            Target->push_back( Value );
            return true;
        }
        Text->push_back( Letter );
    }
    Target->push_back( Value );
    return false;
}
