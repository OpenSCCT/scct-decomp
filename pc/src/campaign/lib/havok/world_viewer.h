// world_viewer.h -- the base of what shows what happens in the world
//
// The library's messages name the visual debugger and call what registers with it a viewer. All
// names of classes, functions and members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_VIEWER_H
#define CAMPAIGN_LIB_HAVOK_WORLD_VIEWER_H

#include "havok_base.h"
#include "hk_math.h"
#include "world/world_listeners.h"

class hkWorld;

// Draws. Only the line is known from what is drawn with it.
class hkDisplayHandler : public hkCountedObject {
public:
    virtual void unk_04(int a, int b, int c, int d, int e) = 0;
    virtual void unk_08(int a, int b, int c, int d) = 0;
    virtual void unk_0c(int a, int b, int c, int d) = 0;
    virtual void unk_10(int a, int b, int c) = 0;
    virtual void unk_14(int a, int b, int c, int d, int e, int f, int g) = 0;
    virtual void unk_18(int a, int b, int c) = 0;
    virtual void displayLine(const hkVector4& start, const hkVector4& end, int color,
        int viewerId) = 0;
    virtual void unk_20(int a, int b, int c) = 0;
    virtual void unk_24(int a, int b, int c) = 0;
    virtual void unk_28(int a, int b, int c, int d) = 0;
};

// Watches a world and draws what it sees there.
class hkWorldViewer : public hkCountedObject, public hkWorldDeletionListener {
public:
    HK_COUNTED_ALLOCATION(HK_USE_VIEWER)

    hkWorldViewer(); // 0x57a640
    virtual ~hkWorldViewer();
    virtual void setWorld(hkWorld* world);
    virtual void worldDeleted(hkWorld* world);

    void setHandler(hkDisplayHandler* handler); // 0x57a5f0
    hkDisplayHandler* getHandler() const { return m_handler; }

    hkWorld* m_world;
    hkDisplayHandler* m_handler;
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_VIEWER_H
