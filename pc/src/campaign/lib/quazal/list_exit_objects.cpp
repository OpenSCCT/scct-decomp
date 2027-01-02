// list_exit_objects.cpp -- two objects of the Quazal Net-Z library that hold lists, and their clean-up at the exit
//
// Every object has a data section of its own, which the byte gate needs to tell them apart.
#include <list>

#include "mem_allocator.h"
#include "thread_variable.h"

namespace Quazal {

// VIEW: the destructor of SessionDescription, to be joined with session_description.h
class SessionDescription {
public:
    ~SessionDescription();                  // 0x48acd0

private:
    unsigned int unk_0[12];
};

#pragma bss_seg(".bss$01")
static std::list<SessionDescription, MemAllocator<SessionDescription> > s_sessions;     // 0x111f5620, name invented
#pragma bss_seg(".bss$02")
static ThreadVariableRegistry s_registry;   // 0x1131b284, the static object of ThreadVariableRegistry::GetInstance
#pragma bss_seg()

} // namespace Quazal
