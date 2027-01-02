// hk_serializable.h -- objects that carry a class description and can be built from a construction record
//
// hkSerializable, hkClass and CinfoFunctions are names in the library's own class table (0x1131b3f4, 0x1131b4a4,
// 0x1131b47c), and so are the members of hkClass and CinfoFunctions.
#ifndef CAMPAIGN_LIB_HAVOK_HK_SERIALIZABLE_H
#define CAMPAIGN_LIB_HAVOK_HK_SERIALIZABLE_H

#include "hk_array.h"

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
    // Takes in another object. Only a world does something here.
    virtual void addObject(hkSerializable* object);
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

// An enumeration of a construction record.
struct hkClassEnum {
    // The names and values of an enumeration.
    struct Item {
        int m_value;
        const char* m_name;
    };

    HK_SIZED_ALLOCATION(hkClassEnum, HK_USE_CLASS)

    const char* getName() const { return m_name; }
    // Both return whether the enumeration has the entry. The names are invented.
    int getNameOfValue(int value, const char** name) const; // 0x7914a0
    int getValueOfName(const char* name, int* value) const; // 0x7914e0

    const char* m_name;
    const Item* m_items;
    int m_numItems;
};

// One member of a construction record, as the class description lists it. The names are invented. Those of the types
// follow a table at 0x111cf3a0, which calls number 18 hkString although it stands for pointers to objects.
struct hkClassMember {
    enum Type {
        TYPE_VOID,
        TYPE_BOOL,
        TYPE_CHAR,
        TYPE_INT8,
        TYPE_UINT8,
        TYPE_INT16,
        TYPE_UINT16,
        TYPE_INT32,
        TYPE_UINT32,
        TYPE_INT64,
        TYPE_UINT64,
        TYPE_REAL,
        TYPE_VECTOR4,
        TYPE_QUATERNION,
        TYPE_MATRIX3,
        TYPE_ROTATION,
        TYPE_TRANSFORM,
        TYPE_POINTER,
        TYPE_OBJECT,
        TYPE_ARRAY,
        TYPE_ENUM,
        TYPE_STRUCT,
        NUM_TYPES
    };
    // The size of an enumeration stands in the flags.
    enum { ENUM_SIZE_SHIFT = 3 };

    HK_SIZED_ALLOCATION(hkClassMember, HK_USE_CLASS)

    hkClassMember(const char* name, const hkClass* memberClass, int type, int subtype, int flags, int offset);

    const char* getName() const { return m_name; }
    int getType() const { return m_type; }
    int getSubtype() const; // 0x502d30
    int getArraySize() const; // 0x502db0
    int getAlignment() const;
    int getSize() const;
    int getElementSize() const;
    // Writes the type as the source has it. Returns the length.
    int getTypeName(char* buffer, int bufferSize) const;
    // Copies one of the listed values. Returns 0 when there is one.
    int getValue(int which, void* value) const;

    // The number of the type with a name, and that of an array's elements.
    static int findType(const char* name);
    static int findElementType(const char* name);

    const char* m_name;
    union {
        // The class of a structure or of an object.
        const hkClass* m_class;
        const hkClassEnum* m_enum;
        // Bits that tell which values follow, and the values.
        const char* m_values;
    };
    unsigned short m_type;
    // The type of an array's elements, or the length of a plain array.
    unsigned short m_subtype;
    unsigned short m_flags;
    unsigned short m_offset;
};

// The construction record of hkClass. An invented name.
struct hkClassCinfo {
    const char* m_name;
    const CinfoFunctions* m_cinfoFunctions;
    const hkClass* m_parent;
    int m_sizeCinfo;
    const hkClassEnum* const* m_declaredEnums;
    int m_numDeclaredEnums;
    const hkClassMember* m_declaredMembers;
    int m_numDeclaredMembers;
};

// The description of a class (table at 0x11149a90). The constructor with eight arguments is at 0x4ff650.
class hkClass : public hkSerializable {
public:
    hkClass()
        : m_name(0),
          m_parent(0),
          m_cinfoFunctions(0),
          m_sizeCinfo(0),
          m_declaredEnums(0),
          m_numDeclaredEnums(0),
          m_declaredMembers(0),
          m_numDeclaredMembers(0)
    {
    }
    hkClass(const hkClassCinfo& cinfo);
    hkClass(const char* name, const hkClass* parent, const CinfoFunctions* cinfoFunctions, int sizeCinfo,
        const hkClassEnum* const* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
        int numDeclaredMembers);

    virtual int getName(char* buffer, int bufferSize) const;
    virtual void setName(const char* name);
    virtual const hkClass* getClass() const;
    virtual const char* getClassName() const; // slot 5
    // Enumerations and members count those of the parent class first.
    virtual const hkClassEnum* getEnum(int index) const;
    virtual int getNumEnums() const;
    virtual const hkClassMember* getMember(int index) const;
    virtual int getNumMembers() const;

    // Whether an object is of this class or of one that comes from it.
    hkBool isInstance(const hkSerializable* object) const; // 0x4ff360
    hkBool isBaseOf(const hkClass* derived) const;
    const hkClassEnum* findEnum(const char* name) const;
    const hkClassMember* findMember(const char* name) const;

    int getSizeCinfo() const; // 0x4ff0e0
    void* create(const void* cinfo) const;
    void initCinfo(void* cinfo) const;
    void destroyCinfo(void* cinfo) const;
    void getCinfo(const void* object, void* cinfo) const;
    void updateFromCinfo(void* object, const void* cinfo) const;
    void getOwned(const void* object, void* owned) const;

    // The numbers of the members that are pointers to objects or arrays of them, and of those that are arrays.
    hkBool findObjectMembers(hkArray<int>& members) const;
    hkBool findArrayMembers(hkArray<int>& members) const;
    // The places of all pointers to objects in a construction record.
    void findObjects(void* cinfo, hkArray<void**>& objects) const;

    const char* m_name;
    const hkClass* m_parent;
    const CinfoFunctions* m_cinfoFunctions;
    int m_sizeCinfo;
    const hkClassEnum* const* m_declaredEnums;
    int m_numDeclaredEnums;
    const hkClassMember* m_declaredMembers;
    int m_numDeclaredMembers;
};

// A class that is put together while the program runs (table at 0x11149ab8).
class hkDynamicClass : public hkClass {
public:
    HK_COUNTED_ALLOCATION(HK_USE_CLASS)

    hkDynamicClass();
    virtual ~hkDynamicClass();
    virtual void setName(const char* name);
    virtual const hkClassEnum* getEnum(int index) const;
    virtual int getNumEnums() const;
    virtual const hkClassMember* getMember(int index) const;
    virtual int getNumMembers() const;

    hkArray<hkClassEnum*> m_enums;
    hkArray<hkClassMember*> m_members;
};

#endif // CAMPAIGN_LIB_HAVOK_HK_SERIALIZABLE_H
