// debug_display.h -- draws for the parts of the library that are being debugged
//
// The library calls it DebugDisplay where it registers it with the visual debugger. All other names
// are invented.
#ifndef CAMPAIGN_LIB_HAVOK_DEBUG_DISPLAY_H
#define CAMPAIGN_LIB_HAVOK_DEBUG_DISPLAY_H

#include "hk_array.h"
#include "hk_math.h"
#include "singleton_registry.h"
#include "world_viewer.h"

class hkDebugDisplayViewer;

// Hands everything on to the viewers that are open. The functions named unk_ belong to those of the
// handler that have the same name.
class hkDebugDisplay : public hkSingleton<hkDebugDisplay> {
public:
    HK_COUNTED_ALLOCATION(HK_USE_VIEWER)

    virtual ~hkDebugDisplay() {}
    static hkCountedObject* create();

    void addViewer(hkDebugDisplayViewer* viewer);    // 0x578320
    void removeViewer(hkDebugDisplayViewer* viewer); // 0x5776c0

    void unk_04(int a, int b, int c, int d, int e);               // 0x577710
    void unk_08(int a, int b, int c, int d);                      // 0x577760
    void unk_0c(int a, int b, int c, int d);                      // 0x5777b0
    void unk_10(int a, int b, int c);                             // 0x577800
    void unk_14(int a, int b, int c, int d, int e, int f, int g); // 0x577840
    void unk_18(int a, int b, int c);                             // 0x5778a0
    void unk_20(int a, int b, int c);                             // 0x5781a0
    void unk_28(int a, int b, int c, int d);                      // 0x5781e0
    void unk_24(int a, int b, int c);                             // 0x578230
    // 0x5778e0
    void displayLine(const hkVector4& start, const hkVector4& end, int color, int viewerId);
    // An arrow from a place along a way.
    // 0x577930
    void displayArrow(const hkVector4& start, const hkVector4& way, int color, int viewerId);
    // Three lines that cross at a place.
    // 0x577cd0
    void displayStar(const hkVector4& center, hkReal halfLength, int color, int viewerId);
    // A square with the normal on it. The plane lies at its distance from offset.
    void displayPlane(const hkVector4& plane, const hkVector4& offset, hkReal halfLength, int color,
                      int viewerId); // 0x577d90

    hkArray<hkDebugDisplayViewer*> m_viewers;
};

// Shows what the program draws through hkDebugDisplay.
class hkDebugDisplayViewer : public hkWorldViewer {
public:
    HK_COUNTED_ALLOCATION(HK_USE_VIEWER)

    hkDebugDisplayViewer(); // 0x5773b0
    virtual ~hkDebugDisplayViewer();

    static hkWorldViewer* create(); // 0x577450
    static void registerViewer();   // 0x5774d0

    static int s_id; // 0x1131bef4
};

#endif // CAMPAIGN_LIB_HAVOK_DEBUG_DISPLAY_H
