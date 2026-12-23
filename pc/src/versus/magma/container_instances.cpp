// container_instances.cpp -- std::vector members for the object lists of the Magma library
#include <map>
#include <string>
#include <vector>
#include "../build.h"
#include "heap.h"
#include "contents.h"
#include "../../unreal_types.h"
#include "shared_object.h"

// std::vector<T, MagmaAllocator<T> >: every member, among them _Insert_n and _Xlen. Each list
// of the library has a copy of its own; which list belongs to which copy is a guess for all but
// the child list of an area.
template class std::vector<MgmChild *, MagmaAllocator<MgmChild *> >;

template class std::vector<MgmArea *, MagmaAllocator<MgmArea *> >;
template class std::vector<MgmMaterial *, MagmaAllocator<MgmMaterial *> >;
template class std::vector<MgmFont *, MagmaAllocator<MgmFont *> >;

// std::map<MgmId, MagmaWideString> and std::map<MgmId, INT>: every member of their trees.
template class std::_Tree<std::_Tmap_traits<MgmId, MagmaWideString, std::less<MgmId>,
    MagmaAllocator<std::pair<const MgmId, MagmaWideString> >, false> >;

template class std::_Tree<std::_Tmap_traits<MgmId, INT, std::less<MgmId>,
    MagmaAllocator<std::pair<const MgmId, INT> >, false> >;

class MgmObject;
typedef std::pair<const MagmaString, MgmObject *> MgmNamePair;

// std::map<MagmaString, MgmObject *>: every member of its tree.
template class std::_Tree<std::_Tmap_traits<MagmaString, MgmObject *, std::less<MagmaString>,
    MagmaAllocator<MgmNamePair>, false> >;

// Two object classes held by reference, one per copy of the list code. Names are guesses.
struct MgmFontPage : MgmReferenceCounted {
};

struct MgmImagePage : MgmReferenceCounted {
};

template void std::vector<MgmReference<MgmFontPage>, MagmaAllocator<MgmReference<MgmFontPage> > >
    ::push_back(const MgmReference<MgmFontPage> &);

template void std::vector<MgmReference<MgmImagePage>, MagmaAllocator<MgmReference<MgmImagePage> > >
    ::push_back(const MgmReference<MgmImagePage> &);

template std::vector<MgmReference<MgmFontPage>, MagmaAllocator<MgmReference<MgmFontPage> > >
    ::~vector();

template void std::vector<MgmTextLine, MagmaAllocator<MgmTextLine> >
    ::push_back(const MgmTextLine &);

// std::map<std::string, MgmArea *>: every member of its tree, among them
// erase(iterator, iterator).
template class std::_Tree<std::_Tmap_traits<std::string, MgmArea *, std::less<std::string>,
    std::allocator<std::pair<const std::string, MgmArea *> >, false> >;

// The class name is invented; no evidence names it.
class MgmSharedReference {
public:
    MgmSharedReference(const MgmSharedReference &Other);
    ~MgmSharedReference();

private:
    MgmReferenceCounted *Object;
};

// std::vector<MgmSharedReference>::push_back
template void std::vector<MgmSharedReference>::push_back(const MgmSharedReference &);

// assign
static __forceinline void assign(SharedObject **destination, SharedObject *const *source)
{
    SharedObject *old = *destination;
    if (*source != old) {
        SharedObject *value;
        if (old) {
            unsigned count = old->references;
            if (count <= 1)
                delete old;
            else
                old->references = count - 1;
        }
        value = *source;
        *destination = value;
        if (value)
            ++value->references;
    }
}

struct SharedObjectIterator { SharedObject *const *position; };

// release_slot
extern "C" void __fastcall release_slot(SharedObject **slot)
{
    SharedObject *object = *slot;
    if (object) {
        unsigned references = object->references;
        if (references <= 1)
            delete object;
        else
            object->references = references - 1;
    }
}

// copy_references
extern "C" SharedObject **__cdecl copy_references(SharedObjectIterator first,
                                                  SharedObjectIterator last,
                                                  SharedObject **destination, void *allocator,
                                                  SharedObject *const *type_hint)
{
    for (; first.position != last.position; ++first.position, ++destination) {
        if (destination) {
            SharedObject *object = *first.position;
            *destination = object;
            if (object)
                ++object->references;
        }
    }
    return destination;
}

// release_range
extern "C" void __cdecl release_range(SharedObject **first, SharedObject **last)
{
    while (first != last) {
        SharedObject *object = *first;
        if (object) {
            unsigned references = object->references;
            if (references <= 1) {
                delete object;
            } else {
                object->references = references - 1;
            }
        }
        ++first;
    }
}

// fill_references
extern "C" void __cdecl fill_references(SharedObject **destination, unsigned count,
                                        SharedObject *const *source, void *allocator,
                                        SharedObject *const *type_hint)
{
    for (; count > 0; --count, ++destination) {
        if (destination) {
            SharedObject *object = *source;
            *destination = object;
            if (object)
                ++object->references;
        }
    }
}

// copy_backward
extern "C" SharedObject ***__cdecl copy_backward(SharedObject ***result, SharedObject **first,
                                                 SharedObject **last, SharedObject **destination)
{
    while (first != last)
        assign(--destination, --last);
    *result = destination;
    return result;
}

// assign_range
extern "C" void __cdecl assign_range(SharedObject **first, SharedObject **last,
                                     SharedObject *const *source)
{
    while (first != last)
        assign(first++, source);
}
