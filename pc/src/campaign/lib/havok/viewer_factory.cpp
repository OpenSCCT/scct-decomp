// viewer_factory.cpp -- makes the viewers of the visual debugger by their names
//
// The names of the functions are invented.
#include "hk_error.h"
#include "viewer_factory.h"

// Makes the factory at the start of the library.
hkCountedObject* hkViewerFactory::create()
{
    return new hkViewerFactory;
}

// Makes the viewer of a name and gives it what it needs.
hkWorldViewer* hkViewerFactory::createViewer(const char* name, hkWorld* world,
    hkDisplayHandler* handler)
{
    for (int i = 0; i < m_entries.getSize(); i++) {
        if (hkString::compare(m_entries.m_data[i].m_name.getText(), name) == 0) {
            hkWorldViewer* viewer = m_entries.m_data[i].m_create();
            viewer->setHandler(handler);
            viewer->setWorld(world);
            return viewer;
        }
    }
    return 0;
}

// Notes how the viewer of a name is made. A name keeps its number when it comes again.
int hkViewerFactory::registerViewer(const char* name, CreateFunction create)
{
    if (hkVisualDebuggerVerbosity >= 1) {
        *hkErrorHandler::getInstance()->getStream() << "VisualDebugger: [";
        hkEndLine(*hkErrorHandler::getInstance()->getStream() << "Registering viewer \"" << name << "\"" << ']');
    }
    hkBool isKnown = false;
    Entry* entry = 0;
    for (int i = 0; i < m_entries.getSize(); i++) {
        if (hkString::compare(m_entries.m_data[i].m_name.getText(), name) == 0) {
            entry = &m_entries.m_data[i];
            isKnown = true;
        }
    }
    if (!isKnown) {
        entry = m_entries.expandBy(1);
        entry->m_name.assign(name);
        entry->m_create = create;
        entry->m_id = m_nextId;
        m_nextId++;
    }
    return entry->m_id;
}
