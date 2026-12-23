// static_objects.c -- static arrays, strings and other objects: construction at start, destruction at exit
//
// guess: the original defines each object in the source that uses it, and the compiler writes both functions. The names of the
// functions are descriptive.
struct StaticObject;

extern int __cdecl register_exit(void (__cdecl *Function)(void));
extern int __cdecl atexit(void (__cdecl *Function)(void));
extern void __fastcall construct_array(struct StaticObject *object);
extern void __fastcall construct_resource_modules(struct StaticObject *object);
extern void __fastcall construct_screen_listener(struct StaticObject *object);
extern void __fastcall destroy_dword_array(struct StaticObject *object);
extern void __fastcall destroy_dword_array_no_init(struct StaticObject *object);
extern void __fastcall destroy_resource_modules(struct StaticObject *object);
extern void __fastcall destroy_screen_listener(struct StaticObject *object);
extern void __fastcall destroy_string(struct StaticObject *object);
extern void __fastcall destroy_ubi_owner(struct StaticObject *object);

extern struct StaticObject UObject_GObjAvailable;
extern struct StaticObject FName_Available;
extern struct StaticObject GLeafNodeStack;
extern struct StaticObject GGlobalId;
extern struct StaticObject FURL_DefaultProtocol;
extern struct StaticObject FURL_DefaultProtocolDescription;
extern struct StaticObject FURL_DefaultName;
extern struct StaticObject FURL_DefaultMap;
extern struct StaticObject FURL_DefaultLocalMap;
extern struct StaticObject FURL_DefaultHost;
extern struct StaticObject FURL_DefaultPortal;
extern struct StaticObject FURL_DefaultMapExt;
extern struct StaticObject FURL_DefaultSaveExt;
extern struct StaticObject GLastNewObjectClass;
extern struct StaticObject GScreenListener;
extern struct StaticObject GResourceModules;
extern struct StaticObject GCdKeyCipher;
extern struct StaticObject GCipher_25cd60;      // guess: another object of GCdKeyCipher's class, which nothing names
extern struct StaticObject GEngineStats;

#define STATIC_DESTRUCTOR(Object, Destroy) \
    void __cdecl finalize_##Object(void) \
    { \
        Destroy(&Object); \
    }

#define STATIC_CONSTRUCTOR(Object, Construct) \
    void __cdecl construct_##Object(void) \
    { \
        Construct(&Object); \
        register_exit(finalize_##Object); \
    }

STATIC_DESTRUCTOR(UObject_GObjAvailable, destroy_dword_array)
STATIC_CONSTRUCTOR(UObject_GObjAvailable, construct_array)
STATIC_DESTRUCTOR(FName_Available, destroy_dword_array)
STATIC_CONSTRUCTOR(FName_Available, construct_array)
STATIC_DESTRUCTOR(GLeafNodeStack, destroy_dword_array)
STATIC_CONSTRUCTOR(GLeafNodeStack, construct_array)
STATIC_DESTRUCTOR(GGlobalId, destroy_string)
STATIC_CONSTRUCTOR(GGlobalId, construct_array)
STATIC_DESTRUCTOR(FURL_DefaultProtocol, destroy_string)
STATIC_CONSTRUCTOR(FURL_DefaultProtocol, construct_array)
STATIC_DESTRUCTOR(FURL_DefaultProtocolDescription, destroy_string)
STATIC_CONSTRUCTOR(FURL_DefaultProtocolDescription, construct_array)
STATIC_DESTRUCTOR(FURL_DefaultName, destroy_string)
STATIC_CONSTRUCTOR(FURL_DefaultName, construct_array)
STATIC_DESTRUCTOR(FURL_DefaultMap, destroy_string)
STATIC_CONSTRUCTOR(FURL_DefaultMap, construct_array)
STATIC_DESTRUCTOR(FURL_DefaultLocalMap, destroy_string)
STATIC_CONSTRUCTOR(FURL_DefaultLocalMap, construct_array)
STATIC_DESTRUCTOR(FURL_DefaultHost, destroy_string)
STATIC_CONSTRUCTOR(FURL_DefaultHost, construct_array)
STATIC_DESTRUCTOR(FURL_DefaultPortal, destroy_string)
STATIC_CONSTRUCTOR(FURL_DefaultPortal, construct_array)
STATIC_DESTRUCTOR(FURL_DefaultMapExt, destroy_string)
STATIC_CONSTRUCTOR(FURL_DefaultMapExt, construct_array)
STATIC_DESTRUCTOR(FURL_DefaultSaveExt, destroy_string)
STATIC_CONSTRUCTOR(FURL_DefaultSaveExt, construct_array)
STATIC_DESTRUCTOR(GLastNewObjectClass, destroy_string)
STATIC_CONSTRUCTOR(GLastNewObjectClass, construct_array)
STATIC_DESTRUCTOR(GScreenListener, destroy_screen_listener)
STATIC_CONSTRUCTOR(GScreenListener, construct_screen_listener)
STATIC_DESTRUCTOR(GResourceModules, destroy_resource_modules)
STATIC_CONSTRUCTOR(GResourceModules, construct_resource_modules)
STATIC_DESTRUCTOR(GCdKeyCipher, destroy_ubi_owner)
STATIC_DESTRUCTOR(GCipher_25cd60, destroy_ubi_owner)
STATIC_DESTRUCTOR(GEngineStats, destroy_dword_array_no_init)

// The objects of core/output_device_file_cleanup.cpp and render/vertex_pool_cleanup.cpp need no construction.
extern void __cdecl finalize_GLogFile(void);
extern void __cdecl finalize_first_vertex_pool(void);

// register_log_file_cleanup
void __cdecl register_log_file_cleanup(void)
{
    atexit(finalize_GLogFile);
}

// register_vertex_pool_cleanup
void __cdecl register_vertex_pool_cleanup(void)
{
    atexit(finalize_first_vertex_pool);
}

// cleanup_install_2de4b4: gives an object back the vtable of its base class at exit
struct StaticMethodsRecord { const void *methods; };
extern struct StaticMethodsRecord static_install_37509c;
extern const void *const methods_2e4f34[];

void cleanup_install_2de4b4(void)
{
    static_install_37509c.methods = methods_2e4f34;
}
