// core_class_registration.cpp -- gives the classes of the library their numbers
#include "well_known_handle.h"

namespace Quazal {

// VIEW: parts of the classes of the library, to be joined with id_generator.h, promotion_referee_definition.h,
// root_do.h, session_definition.h and station_definition.h
class IDGeneratorClass {
public:
    static void Register(unsigned int id);
};
// VIEW: part of PromotionRefereeClass
class PromotionRefereeClass {
public:
    static void Register(unsigned int id);
    static unsigned int s_id;
};
// VIEW: part of RootDOClass
class RootDOClass {
public:
    static void Register(unsigned int id);
};
// VIEW: part of SessionClass
class SessionClass {
public:
    static void Register(unsigned int id);
    static unsigned int s_id;
};
// VIEW: part of StationClass
class StationClass {
public:
    static void Register(unsigned int id);
};

// Registers the classes of the library itself. The names are invented.
class CoreClasses {
public:
    virtual ~CoreClasses();                                                             // slot 0: 0x4b47b0
    virtual void Register();                                                            // slot 1: 0x4b46f0
};

void TraceNothing(unsigned char first, unsigned char second, unsigned char third);       // 0x095bab0
extern unsigned char g_libraryMajor;                                                    // 0x111cd796: invented name
extern unsigned char g_libraryMinor;                                                    // 0x111cd794: invented name
extern unsigned char g_libraryPatch;                                                    // 0x111cd795: invented name
extern unsigned int g_nextClassId;                                                      // 0x111cd80c: invented name
extern WellKnownHandle g_promotionRefereeHandle;                                        // 0x1131b1e0: invented name
extern WellKnownHandle g_sessionHandle;                                                 // 0x1131b1a0: invented name

// CoreClasses::Register -- numbers the classes and the two objects that exist once. The name is invented.
void CoreClasses::Register()
{
    TraceNothing(g_libraryMajor, g_libraryMinor, g_libraryPatch);
    IDGeneratorClass::Register(g_nextClassId + 3);
    PromotionRefereeClass::Register(g_nextClassId + 4);
    RootDOClass::Register(g_nextClassId);
    SessionClass::Register(g_nextClassId + 2);
    StationClass::Register(g_nextClassId + 1);
    g_nextClassId += 5;
    g_promotionRefereeHandle.SetClass(PromotionRefereeClass::s_id);
    g_sessionHandle.SetClass(SessionClass::s_id);
}

} // namespace Quazal
