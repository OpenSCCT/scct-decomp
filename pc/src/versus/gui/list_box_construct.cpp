// list_box_construct.cpp -- UmoListEditBox_GameMode::InternalConstructor
//
// The base constructors down to FUnknown's are expanded here.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../object/object.h"
#include "gui_controls.h"

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}

// UmoListEditBox_GameMode::InternalConstructor
void UmoListEditBox_GameMode::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UmoListEditBox_GameMode;
}
