// hit_proxies.h -- what the mouse can hit in an editor viewport
//
// The class names stand as text in the image (each class compares a text with its own name and with the name of its
// base). The names of the functions and members are invented.
#ifndef CAMPAIGN_ENGINE_HIT_PROXIES_H
#define CAMPAIGN_ENGINE_HIT_PROXIES_H

#include "../core/app_strings.h"

class AActor;

// The base of all hit proxies (table of HActor at 0xaa7d0 and 0xaa7f0 shows its last two slots).
struct HHitProxy {
    INT Size;           // 0x4: set when the viewport takes the proxy
    INT Parent;         // 0x8

    virtual const TCHAR *GetName() const { return L"HHitProxy"; }                                       // 0xaa7a0
    virtual UBOOL IsA(const TCHAR *Name) const { return appStricmp(L"HHitProxy", Name) == 0; }          // 0xaa7b0
    virtual INT GetCursor() { return 1; }                                                               // 0xaa7d0
    virtual AActor *GetActor() { return 0; }                                                            // 0xaa7f0
};

// The two functions that every class of hit proxies has.
#define DECLARE_HIT_PROXY(Class, Base) \
    virtual const TCHAR *GetName() const { return L#Class; } \
    virtual UBOOL IsA(const TCHAR *Name) const { return appStricmp(L#Class, Name) == 0 || Base::IsA(Name); }

#endif // CAMPAIGN_ENGINE_HIT_PROXIES_H
