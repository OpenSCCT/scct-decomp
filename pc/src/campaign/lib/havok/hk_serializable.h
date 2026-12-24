// hk_serializable.h -- objects that carry a class description and can be built from a construction record
//
// hkSerializable, hkClass and CinfoFunctions are names in the library's own class table (0x1131b3f4, 0x1131b4a4,
// 0x1131b47c), and so are the members of hkClass and CinfoFunctions.
#ifndef CAMPAIGN_LIB_HAVOK_HK_SERIALIZABLE_H
#define CAMPAIGN_LIB_HAVOK_HK_SERIALIZABLE_H

#include "havok_base.h"

class hkClass;

// The base of every object with a class description (table at 0x110c1d64). The method names except getClass are
// invented; what they do shows in the name map at *0x1131b3f0.
class hkSerializable : public hkCountedObject {
public:
    enum { HAS_NAME = 0x8000 };

    hkSerializable() {}
    virtual ~hkSerializable()
    {
        if (m_memorySize & HAS_NAME) {
            m_memorySize &= ~HAS_NAME;
            hkSerializable::setName(0);
        }
    }
    // Copies the object's name into the buffer.
    virtual int getName(char* buffer, int bufferSize) const;
    virtual void setName(const char* name);
    virtual const hkClass* getClass() const;
    virtual void addStatistics(void* collector) const;
};

// The functions through which a file reader makes and changes objects of a class. The names are the library's.
struct CinfoFunctions {
    void* (*createFunc)(const void* cinfo);
    void (*initCinfoFunc)(void* cinfo);
    void (*destroyCinfoFunc)(void* cinfo);
    void (*getCinfoFunc)(const void* object, void* cinfo);
    void (*updateFromCinfoFunc)(void* object, const void* cinfo);
    void (*getOwnedFunc)(const void* object, void* owned);
};

struct hkClassEnum;

// One member of a construction record, as the class description lists it. Invented names.
struct hkClassMember {
    const char* m_name;
    const hkClass* m_class;
    unsigned short m_type;
    unsigned short m_subtype;
    unsigned short m_flags;
    unsigned short m_offset;
};

// The description of a class. The constructor is at 0x4ff650.
class hkClass : public hkSerializable {
public:
    hkClass(const char* name, const hkClass* parent, const CinfoFunctions* cinfoFunctions, int sizeCinfo,
        const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
        int numDeclaredMembers);

    virtual const hkClass* getClass() const;
    virtual const char* getClassName() const; // slot 5

    const char* m_name;
    const hkClass* m_parent;
    const CinfoFunctions* m_cinfoFunctions;
    int m_sizeCinfo;
    const hkClassEnum* m_declaredEnums;
    int m_numDeclaredEnums;
    const hkClassMember* m_declaredMembers;
    int m_numDeclaredMembers;
};

#endif // CAMPAIGN_LIB_HAVOK_HK_SERIALIZABLE_H
