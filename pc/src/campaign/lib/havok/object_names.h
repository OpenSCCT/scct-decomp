// object_names.h -- the names of objects in a file, and the lists of known classes and texts
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_OBJECT_NAMES_H
#define CAMPAIGN_LIB_HAVOK_OBJECT_NAMES_H

#include "hk_serializable.h"
#include "pointer_map.h"
#include "string_map.h"
#include "text_string.h"

// Finds objects by their names and names by their objects (table at 0x1114a134).
class hkObjectNames : public hkCountedObject {
public:
    // Returns 0 when there is one.
    virtual int findObject(const char* name, void** object) const = 0;
    virtual int findName(const void* object, const char** name) const = 0;
    virtual int getSize() const = 0;
    virtual void getObjects(hkArray<void*>& objects) const = 0;
    // The first keeps a reference to a counted object, the second does not.
    virtual void addObject(void* object, const char* name) = 0;
    virtual void addPlainObject(void* object, const char* name) = 0;
};

// The table is at 0x1114a150.
class hkDefaultObjectNames : public hkObjectNames {
public:
    // Both directions. An address with its lowest bit set belongs to an object without a reference.
    struct Names {
        HK_SIZED_ALLOCATION(Names, HK_USE_MAP)

        void add(void* object, const char* name);
        __forceinline void addInline(void* object, const char* name)
        {
            char* copy = hkString::duplicate(name);
            m_objects.insert(copy, (unsigned int)object);
            m_names.insert((unsigned int)object, (unsigned int)copy);
        }

        hkStringMap m_objects;
        hkPointerMap m_names;
    };

    HK_COUNTED_ALLOCATION(HK_USE_ARCHIVE)
    enum { PLAIN_OBJECT = 1 };

    hkDefaultObjectNames();
    virtual ~hkDefaultObjectNames();
    virtual int findObject(const char* name, void** object) const;
    virtual int findName(const void* object, const char** name) const;
    virtual int getSize() const;
    virtual void getObjects(hkArray<void*>& objects) const;
    virtual void addObject(void* object, const char* name);
    virtual void addPlainObject(void* object, const char* name);

    Names* m_names;
};

// Keeps one copy of each text (table at 0x1114a19c).
class hkTextPool : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_IMPORT)

    hkTextPool();
    virtual ~hkTextPool();
    virtual const char* add(const char* text);

    hkStringMapOf<char*>* m_texts;
};

// The classes that an archive may hold (table at 0x1114a1a4).
class hkClassNames : public hkCountedObject {
public:
    virtual void addClass(const hkClass* type, const char* name) = 0;
    virtual const hkClass* findClass(const char* name) const = 0;
    virtual const char* findName(const hkClass* type) const = 0;
    virtual void getClasses(hkArray<const hkClass*>& classes) const = 0;
};

// The table is at 0x1114a1b8.
class hkDefaultClassNames : public hkClassNames {
public:
    struct Names {
        HK_SIZED_ALLOCATION(Names, HK_USE_MAP)

        hkDefaultObjectNames m_names;
    };

    HK_COUNTED_ALLOCATION(HK_USE_ARCHIVE)

    hkDefaultClassNames();
    virtual ~hkDefaultClassNames();
    virtual void addClass(const hkClass* type, const char* name);
    virtual const hkClass* findClass(const char* name) const;
    virtual const char* findName(const hkClass* type) const;
    virtual void getClasses(hkArray<const hkClass*>& classes) const;

    Names* m_names;
};

#endif // CAMPAIGN_LIB_HAVOK_OBJECT_NAMES_H
