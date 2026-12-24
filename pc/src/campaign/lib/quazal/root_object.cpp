// root_object.cpp -- the memory operators of the Quazal Net-Z objects, and two empty base functions
#include "root_object.h"

#include "empty_destructor.h"
#include "root_object_partial.h"

namespace Quazal {

// RootObject::operator new -- takes an object from the default manager. The name of the class is invented.
void *RootObject::operator new(size_t size)
{
    return MemoryManager::Allocate(MemoryManager::GetDefault(), size, L"Unknown", 0, ALLOC_OBJECT);
}

// RootObject::operator new -- takes an object and notes the place in the source. The name of the class is invented.
void *RootObject::operator new(size_t size, const wchar_t *file, unsigned int line)
{
    return MemoryManager::Allocate(MemoryManager::GetDefault(), size, file, line, ALLOC_OBJECT);
}

// RootObject::operator new[] -- takes an array of objects. The name of the class is invented.
void *RootObject::operator new[](size_t size)
{
    return MemoryManager::Allocate(MemoryManager::GetDefault(), size, L"Unknown", 0, ALLOC_OBJECT_ARRAY);
}

// RootObject::operator new[] -- takes an array and notes the place in the source. The name of the class is invented.
void *RootObject::operator new[](size_t size, const wchar_t *file, unsigned int line)
{
    return MemoryManager::Allocate(MemoryManager::GetDefault(), size, file, line, ALLOC_OBJECT_ARRAY);
}

// RootObject::operator delete -- gives an object back. The name of the class is invented.
void RootObject::operator delete(void *block)
{
    MemoryManager::Release(MemoryManager::GetDefault(), block, ALLOC_OBJECT);
}

// RootObject::operator delete[] -- gives an array of objects back. The name of the class is invented.
void RootObject::operator delete[](void *block)
{
    MemoryManager::Release(MemoryManager::GetDefault(), block, ALLOC_OBJECT_ARRAY);
}

// RootObject::operator delete -- gives an object back whose constructor failed. The name of the class is invented.
void RootObject::operator delete(void *block, const wchar_t *, unsigned int)
{
    MemoryManager::Release(MemoryManager::GetDefault(), block, ALLOC_OBJECT);
}

// RootObject::operator delete[] -- gives an array back whose constructor failed. The name of the class is invented.
void RootObject::operator delete[](void *block, const wchar_t *, unsigned int)
{
    MemoryManager::Release(MemoryManager::GetDefault(), block, ALLOC_OBJECT_ARRAY);
}

} // namespace Quazal

// UnkType_10d9d560::UnkType_10d9d560 (0x49d560) -- an empty base constructor. The name is a placeholder.
UnkType_10d9d560::UnkType_10d9d560()
{
}

// UnkType_10d9d570::~UnkType_10d9d570 (0x49d570) -- an empty base destructor. The name is a placeholder.
UnkType_10d9d570::~UnkType_10d9d570()
{
}
