// garbage_collection.cpp -- finding and destroying the objects that nothing refers to
#include "../core/archive.h"
#include "../classes/object_globals.h"
#include "../engine/engine_globals.h"
#include "object.h"
#include "objects.h"
#include "object_flags.h"
#include "object_destroy.h"
#include "../build.h"
#include "../core/memory_allocator.h"

// GObjObjects (0x10cc9e80) and a second object list (0x10cc9e5c).
extern UObject** GObjObjects_Data;
extern INT GObjObjects_Num;
extern DWORD** GObjRoots_Data;
extern INT GObjRoots_Num;
// Unnamed global at 0x10c97144: garbage collection is skipped while it is set.

class FArchiveTagUsed : public FArchive
{
public:
	FArchiveTagUsed();
	FArchive& operator<<( UObject*& Object );
	UObject* Context;
};

__declspec(noinline) FArchiveTagUsed::FArchiveTagUsed()
: Context( 0 )
{
	ArVer = 0xaf; ArNetVer = 2000; ArLicenseeVer = 0;
	ArIsLoading = ArIsSaving = ArIsTrans = ArIsPersistent = 0;
	ArForEdit = ArForClient = ArForServer = 1;
	ArIsError = ArIsCriticalError = 0;
	unk_34 = 3; MaxTextLength = 0; Limit = -1;
	GSerializedObject_10c925fc = 0;
	for( INT i = 0; i < GObjObjects_Num; i++ )
		if( GObjObjects_Data[i] )
			GObjObjects_Data[i]->ObjectFlags |= RF_Unreachable | RF_TagGarbage;
	for( INT j = 0; j < GObjRoots_Num; j++ )
		if( GObjRoots_Data[j] )
			GObjRoots_Data[j][1] |= 2;
}

inline void operator delete(void *Ptr)
{
    GMalloc->Free(Ptr);
}

// Neutral name; one of the FArchive subclasses with an implicit destructor.
class FArchive_1da30 : public FArchive
{
public:
    FArchive_1da30() {}
};

// RVA 0x1da30 is the compiler-generated FArchive_1da30::`scalar deleting
// destructor' (??_G).

// UObject::PurgeGarbage
void UObject::PurgeGarbage()
{
    if (GNoGarbageCollection)
        return;

    // Finish the unreachable objects, then free those that are not built into the program.
    INT i;
    for (i = 0; i < GObjObjects.Num(); i++) {
        UObject *Object = GObjObjects(i);
        if (Object && (Object->GetFlags() & RF_Unreachable)
            && (!(Object->GetFlags() & RF_Native) || GPurgeNativeObjects))
            Object->ConditionalDestroy();
    }
    for (i = 0; i < GObjObjects.Num(); i++)
        if (GObjObjects(i) && (GObjObjects(i)->GetFlags() & RF_Unreachable)
            && !(GObjObjects(i)->GetFlags() & RF_Native))
            delete GObjObjects(i);
}

// RVA 0x1db10.
void UObject::CollectGarbage( DWORD KeepFlags )
{
	if( !GNoGarbageCollection )
	{
		FArchiveTagUsed TagUsedAr;
		SerializeRootSet( TagUsedAr, KeepFlags, RF_TagGarbage );
		PurgeGarbage();
	}
}

// Scaffolding for the link, not part of the units.
void Escape( void* );
void Driver_1db10( DWORD KeepFlags )
{
	Escape( &GNoGarbageCollection );
	UObject::CollectGarbage( KeepFlags );
}

void Driver_1da60()
{
    UObject::PurgeGarbage();
}

void Escape(void *);
void Driver_1da30(FArchive_1da30 *A, void *Mem)
{
    Escape(&GMalloc);
    new (Mem) FArchive_1da30;
    delete A;
}
