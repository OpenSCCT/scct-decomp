// Work item 0343: Versus RVA 0x96ec0-0x9719f.
//
// 0x97140 is the UGlobalTempObjects default constructor (vtable 0x10c0bb60,
// its deleting destructor follows at 0x971a0): a TArray member at 0x28 and an
// inlined UObject::AddToRoot() (GObjRoot.AddItem(this), with FArray::Add out
// of line). It is an LTCG function: "this" arrives on the stack (ret 4).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/core_globals.h"
#include "../core/output_device.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_add_item.h"
#include "interactions.h"
#include "../input/input.h"

extern TArray<UObject*> GObjRoot;

inline void UObject::AddToRoot()
{
	GObjRoot.AddItem(this);
}

class UGlobalTempObjects : public UObject
{
public:
	TArray<UObject**> GlobalObjectPtrs;   // 0x28
	static void InternalConstructor(void *Storage);
	UGlobalTempObjects();
	virtual ~UGlobalTempObjects();
};

// RVA 0x97140
UGlobalTempObjects::UGlobalTempObjects()
{
	AddToRoot();
}

// RVA 0x96ec0: UGameEngine::InputEvent (UGameEngine vtable slot 31).
// UInteractionMaster::MasterProcessKeyEvent at 0x10fb70 takes "this" in ESI
// (LTCG). The flag at InteractionMaster+0x40 bit 0 is unnamed.

class UViewport : public UObject
{
public:
	DWORD UViewportData[17];
	UInput* Input;     // 0x6c
};

class UClient : public UObject
{
public:
	DWORD UClientData[31];
	UInteractionMaster* InteractionMaster;   // 0xa4
};

class UGameEngine : public UObject
{
public:
	DWORD unk_28[2];
	UClient* Client;   // 0x30
	UBOOL InputEvent(UViewport* Viewport, EInputKey iKey, EInputAction State, FLOAT Delta);
};

UBOOL UGameEngine::InputEvent(UViewport* Viewport, EInputKey iKey, EInputAction State, FLOAT Delta)
{
	if (!GIsRunning)
		return 0;
	if (Client->InteractionMaster && Client->InteractionMaster->MasterProcessKeyEvent(iKey, State, Delta))
	{
		if (State == IST_Release || Client->InteractionMaster->bRequireRawJoystick)
			Viewport->Input->PreProcess(iKey, State, Delta);
		return 1;
	}
	if (Viewport->Input->PreProcess(iKey, State, Delta) && Viewport->Input->Process(*GLog, iKey, State, Delta))
		return 1;
	return 0;
}

// Scaffolding for the link, not part of the unit.
// Stand-in body for UInteractionMaster::MasterProcessKeyEvent (0x10fb70) so
// the linker gives it the retail ESI "this" convention.
UBOOL ProcessHelper(void* List, EInputKey* Key, EInputAction* Action, FLOAT* Delta);
UBOOL NotifyHelper(UInteractionMaster* M, void* List);
UBOOL UInteractionMaster::MasterProcessKeyEvent(EInputKey iKey, EInputAction State, FLOAT Delta)
{
	if (ProcessHelper(&BaseMenu, &iKey, &State, &Delta))
		return NotifyHelper(this, &Console);
	if (ProcessHelper(&GlobalInteractions, &iKey, &State, &Delta))
		return NotifyHelper(this, &GlobalInteractions.ArrayNum);
	return 0;
}
void Escape(void*);
void* operator new(unsigned int Size, void* Where);
void Driver_96ec0(UGameEngine* E, UViewport* V, EInputKey K, EInputAction A, FLOAT D, UInteractionMaster* M)
{
	Escape(&GIsRunning);
	Escape(&GLog);
	UBOOL (UGameEngine::*P)(UViewport*, EInputKey, EInputAction, FLOAT) = &UGameEngine::InputEvent;
	Escape(&P);
	E->InputEvent(V, K, A, D);
}
void Driver_97140(void* X)
{
	Escape(&GObjRoot);
	new(X) UGlobalTempObjects;
}
void Driver2_97140(void* X)
{
	new(X) UGlobalTempObjects;
}

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}

// InternalConstructor constructs the registered class in storage supplied by the object system.
void UGlobalTempObjects::InternalConstructor(void *Storage)
{
    new((EInternal *)Storage) UGlobalTempObjects;
}

// Never a unit of its own. The body follows the recorded unit
// versus-array-actor-pointer-destructor, which retail shares among all arrays of four-byte
// elements. With the body in the link the clean-up of a constructor passes the array on the stack,
// as retail does.

template<class T> TArray<T>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(T));
}

template class TArray<INT>;
template class TArray<UObject **>;

// Scaffolding for the link, not part of the units.
void Driver_DestroyArrays(TArray<INT> *Integers, TArray<UObject **> *Pointers)
{
    Integers->~TArray();
    Pointers->~TArray();
}
void Driver_DestroyMoreArrays(TArray<INT> *Integers, TArray<UObject **> *Pointers)
{
    Pointers->~TArray();
    Integers->~TArray();
}
