// audio_class_objects.c -- the UClass objects of the audio library: construction at start, destruction at exit
//
// The library is built without optimization. class_objects.c has the other classes.
struct RuntimeClass;

extern int __cdecl atexit(void (__cdecl *Function)(void));
extern void __fastcall construct_runtime_class(struct RuntimeClass *Class, float unused_argument);
extern void __fastcall destroy_runtime_class(struct RuntimeClass *Class);

extern struct RuntimeClass class_object_USound;
extern struct RuntimeClass class_object_UAudioSubsystem;
extern struct RuntimeClass class_object_UI3DL2Listener;

// The zero stack word is the constructor's extra argument.
#define STATIC_CLASS(Class) \
    void __cdecl finalize_class_##Class(void) \
    { \
        destroy_runtime_class(&class_object_##Class); \
    } \
    void __cdecl construct_class_##Class(void) \
    { \
        construct_runtime_class(&class_object_##Class, 0.0f); \
        atexit(finalize_class_##Class); \
    }

STATIC_CLASS(USound)
STATIC_CLASS(UAudioSubsystem)
STATIC_CLASS(UI3DL2Listener)
