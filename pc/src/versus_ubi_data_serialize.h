// versus_ubi_data_serialize.h -- clDataSerialize, which turns a list of data into bytes and back
#ifndef VERSUS_UBI_DATA_SERIALIZE_H
#define VERSUS_UBI_DATA_SERIALIZE_H

#include "versus_ubi_data_list.h"

// The letters that say what follows.
const char ListBegin = '[';
const char ListEnd = ']';
const char TextMark = 's';
const char LongMark = 'L';
const char BinaryMark = 'b';

class clDataSerialize : public virtual ExtAlloc::OverrideAllocOperators {
public:
    clDataSerialize();
    virtual ~clDataSerialize();

    bool Load( const clDataBin* Source, clDataList* Target );
    bool Save( const clDataList* List, clDataBin* Target );

private:
    bool LoadList( const clDataBin* Source, const char** Position, clDataList* Target );
    bool LoadText( const clDataBin* Source, const char** Position, clDataList* Target );
    bool LoadLong( const clDataBin* Source, const char** Position, clDataList* Target );
    bool LoadBinary( const clDataBin* Source, const char** Position, clDataList* Target );
    bool SaveList( const clDataList* List, clDataBin* Target );
    bool SaveText( const clDataStr* Value, clDataBin* Target );
    bool SaveTextReference( const clDataStrRef* Value, clDataBin* Target );
    bool SaveLong( const clDataLong* Value, clDataBin* Target );
    bool SaveBinary( const clDataBin* Value, clDataBin* Target );
    bool SaveData( const clData* Value, clDataBin* Target );
};

#endif
