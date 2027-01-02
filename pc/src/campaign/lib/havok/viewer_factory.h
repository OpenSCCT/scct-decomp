// viewer_factory.h -- makes the viewers of the visual debugger by their names
//
// The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_VIEWER_FACTORY_H
#define CAMPAIGN_LIB_HAVOK_VIEWER_FACTORY_H

#include "hk_object_array.h"
#include "singleton_registry.h"
#include "text_string.h"
#include "world_viewer.h"

// How much the visual debugger says about itself.
extern int hkVisualDebuggerVerbosity; // 0x1131c090

// Makes viewers by their names.
class hkViewerFactory : public hkSingleton<hkViewerFactory> {
public:
    HK_COUNTED_ALLOCATION(HK_USE_BASE)

    typedef hkWorldViewer* (*CreateFunction)();

    struct Entry {
        HK_SIZED_ALLOCATION(Entry, HK_USE_ARRAY)
        void* operator new(unsigned int, void* place) { return place; }

        hkString m_name;
        CreateFunction m_create;
        int m_id;
    };

    hkViewerFactory() : m_nextId(0) {}

    static hkCountedObject* create();
    // Returns 0 for a name that nobody registered.
    // 0x579be0
    hkWorldViewer* createViewer(const char* name, hkWorld* world, hkDisplayHandler* handler);
    // Returns the number that the viewer has from now on.
    int registerViewer(const char* name, CreateFunction create); // 0x57a280

    int m_nextId;
    hkObjectArray<Entry> m_entries;
};

#endif // CAMPAIGN_LIB_HAVOK_VIEWER_FACTORY_H
