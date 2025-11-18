#include "Allocator.h"
#include "Manager/MemoryManager.h"

void* BaseAllocator::Allocate(uint64 Size)
{
	return malloc(Size);
}

void BaseAllocator::Release(void* Ptr)
{
	free(Ptr);
}

#if defined(_WIN32)
void* StompAllocator::Allocate(uint64 Size)
{
	const uint64 pageCount = (Size + ALLOCATOR::PAGE_SIZE - 1) / ALLOCATOR::PAGE_SIZE;
	const uint64 dataOffset = pageCount * ALLOCATOR::PAGE_SIZE - Size;
	void* baseAddress{ VirtualAlloc(nullptr, pageCount * ALLOCATOR::PAGE_SIZE, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE) };
	return baseAddress == nullptr ? nullptr : static_cast<void*>(static_cast<int8*>(baseAddress) + dataOffset);
}

void StompAllocator::Release(void* Ptr)
{
	const uint64 address = reinterpret_cast<int64>(Ptr);
	const uint64 baseAddress = address - (address % ALLOCATOR::PAGE_SIZE);
	VirtualFree(reinterpret_cast<void*>(baseAddress), 0, MEM_RELEASE);
}
#endif

void* PoolAllocator::Allocate(uint64 Size)
{
	return MemoryManager::GetInstance()->Allocate(Size);
}

void PoolAllocator::Release(void* Ptr)
{
	MemoryManager::GetInstance()->Release(Ptr);
}