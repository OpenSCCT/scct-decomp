// platform_mutex.cpp -- the Win32 lock of the Quazal Net-Z library
#include "critical_section.h"

namespace Quazal {

// PlatformMutex::Enter -- waits for the lock. The name is invented.
void PlatformMutex::Enter()
{
    EnterCriticalSection(m_pSection);
}

// PlatformMutex::Leave -- frees the lock. The name is invented.
void PlatformMutex::Leave()
{
    LeaveCriticalSection(m_pSection);
}

// PlatformMutex::AllocateSection -- takes the memory of a critical section. The name is invented.
void *PlatformMutex::AllocateSection(const wchar_t *file, unsigned int line)
{
    return MemoryManager::Allocate(MemoryManager::GetDefault(), sizeof(CRITICAL_SECTION), file, line,
                                   ALLOC_SYNCHRONIZATION);
}

// PlatformMutex::ReleaseSection -- gives the memory of a critical section back. The name is invented.
void PlatformMutex::ReleaseSection(void *section)
{
    MemoryManager::Release(MemoryManager::GetDefault(), section, ALLOC_SYNCHRONIZATION);
}

} // namespace Quazal
