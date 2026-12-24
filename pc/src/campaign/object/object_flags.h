// object_flags.h -- UObject::ObjectFlags
//
// Proved in Campaign code: RF_Load, RF_Transactional, RF_StateChanged, RF_InEndState, RF_Destroyed, RF_DebugPostLoad,
// RF_DebugSerialize and RF_DebugDestroy. The others are taken over from the Versus executable, unproved.
#ifndef CAMPAIGN_OBJECT_OBJECT_FLAGS_H
#define CAMPAIGN_OBJECT_OBJECT_FLAGS_H

enum EObjectFlags {
    RF_Transactional      = 0x00000001,
    RF_Unreachable        = 0x00000002,     // garbage collection has not reached it yet
    RF_Public             = 0x00000004,     // other packages may refer to it
    RF_TagImp             = 0x00000008,     // SavePackage: listed among the imports
    RF_TagExp             = 0x00000010,     // SavePackage: listed among the exports
    RF_TagGarbage         = 0x00000040,     // about to be destroyed
    RF_PerObjectLocalized = 0x00000100,
    RF_NeedLoad           = 0x00000200,     // guess: the package has not read it yet
    RF_EliminateObject    = 0x00000400,     // guess: references to it are cleared
    RF_StateChanged       = 0x00001000,     // it went to another state while a function of the state ran
    RF_InEndState         = 0x00002000,
    RF_Transient          = 0x00004000,     // never saved
    RF_Preloading         = 0x00008000,     // ULinkerLoad::Preload is reading it
    RF_LoadForClient      = 0x00010000,
    RF_LoadForServer      = 0x00020000,
    RF_LoadForEdit        = 0x00040000,
    RF_NotForClient       = 0x00100000,
    RF_NotForServer       = 0x00200000,
    RF_NotForEdit         = 0x00400000,
    RF_Destroyed          = 0x00800000,     // Destroy has run
    RF_NeedPostLoad       = 0x01000000,     // guess: PostLoad has still to run
    RF_HasStack           = 0x02000000,     // it has a script state
    RF_Native             = 0x04000000,     // compiled into the program
    RF_Marked             = 0x08000000,
    RF_ErrorShutdown      = 0x10000000,
    RF_DebugPostLoad      = 0x20000000,     // UObject::PostLoad has run
    RF_LoadedName         = 0x20000000,     // on a name: guess, a package file being read lists it
    RF_DebugSerialize     = 0x40000000,     // UObject::Serialize has run
    RF_DebugDestroy       = 0x80000000,     // UObject::Destroy has run
    RF_LoadContextFlags   = RF_LoadForClient | RF_LoadForServer | RF_LoadForEdit,
    RF_Load               = 0x067f00a5      // what a package keeps of the flags of an export
};

#endif // CAMPAIGN_OBJECT_OBJECT_FLAGS_H
