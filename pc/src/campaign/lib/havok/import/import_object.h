// import_object.h -- the base of everything that a Havok 1 .hke file holds
//
// The names in this file are invented; "World", "Subspace" and the like are what the file reader
// calls the objects.
#ifndef CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_OBJECT_H
#define CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_OBJECT_H

#include "import_log.h"
#include "import_stream.h"

class hkImportObject : public hkBaseObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    hkImportObject();
    virtual ~hkImportObject();
    virtual hkString getName() const;
    virtual const char* getTypeName() const = 0;
    virtual int getCount() const = 0;

    const char* getNameText() const { return m_name; }
    void makeName();
    void setName(const char* name);
    void skipSection(
        const char* reason, hkImportStream& stream, const char* endToken, hkImportLog& log,
            hkBool isMarker);

    char* m_name;
    char m_text[200];
    hkImportToken m_token;
};

#endif // CAMPAIGN_LIB_HAVOK_IMPORT_IMPORT_OBJECT_H
