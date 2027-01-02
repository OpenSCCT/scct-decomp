// global_objects.cpp -- the global objects of the Quazal Net-Z library whose start-up code only calls a constructor
//
// Every object has a data section of its own, which the byte gate needs to tell them apart. Names without a source are
// invented.
#include "global_object_views.h"

namespace Quazal {

class ObjectThreadRoot;

#pragma bss_seg(".bss$01")
static CriticalSection s_referenceLock;                         // 0x1131a678: DuplicatedObject::s_referenceLock
#pragma bss_seg(".bss$02")
static CriticalSection s_schedulerLock;                         // 0x1131a688: Scheduler::s_lock
#pragma bss_seg(".bss$03")
static CriticalSection s_instanceLock;                          // 0x1131a6ac
#pragma bss_seg(".bss$04")
static ThreadVariable<unsigned int> s_lastSystemError(0);       // 0x1131a6cc
#pragma bss_seg(".bss$05")
static ThreadVariable<unsigned int> s_lastErrorCode(0);         // 0x1131a6e4
#pragma bss_seg(".bss$06")
static RandomTable s_randomTable;                               // 0x1131a730
#pragma bss_seg(".bss$07")
static InstanceTable s_instanceTable;                           // 0x1131b110: InstanceTable::s_table
#pragma bss_seg(".bss$08")
static AtomicCounter s_objectCount(1);                          // 0x1131b158
#pragma bss_seg(".bss$09")
static CriticalSection s_referenceCountLock;                    // ReferenceCounted::s_lock
#pragma bss_seg(".bss$10")
static RegisteredClass s_class1;                                // 0x1131b1ac
#pragma bss_seg(".bss$11")
static RegisteredClass s_sessionHandle;                         // 0x1131b1a0: Session::s_handle
#pragma bss_seg(".bss$12")
static AtomicCounter s_threadCount(0);                          // 0x1131b258: ObjectThreadRoot::s_threadCount
#pragma bss_seg(".bss$13")
static ThreadVariable<ObjectThreadRoot *> s_currentThread(0);   // 0x1131b240: ObjectThreadRoot::s_current
#pragma bss_seg(".bss$14")
static RegisteredClass s_class2;                                // 0x1131b314
#pragma bss_seg(".bss$15")
static WaterMark s_dispatchQueue(L"PRUDP Dispatch Queue", 60000);       // 0x1131b320
#pragma bss_seg(".bss$16")
static WaterMark s_slidingWindow(L"PRUDP Sliding Window", 60000);       // 0x1131b344
#pragma bss_seg(".bss$17")
static RegisteredClass s_class3;                                // 0x1131b3a0
#pragma bss_seg()

} // namespace Quazal
