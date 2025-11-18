#pragma once
#include "SingletonManager.h"
#include "Engine/Memory/Memory.h"

class MemoryPool
{
private:
	uint64 allocSize{};
	Atomic<uint64> allocCount{};
	SharedMutex poolMtx{};
	Queue<MemoryHeader*> queue{};

public:
	MemoryPool(uint64 AllocSize) :allocSize(AllocSize) {}
	~MemoryPool();

	void Push(MemoryHeader* Ptr);
	MemoryHeader* Pop();
};

class MemoryManager : public SingletonManager<MemoryManager>
{
private:
	Vector<MemoryPool*> pools{};

	Array<MemoryPool*, MEMORY::MAX_ALLOC_SIZE + 1> poolTable{};

public:
	bool Init()override;
	void Deinitialize()override;
	void* Allocate(uint64 Size);
	void Release(void* Ptr);

};

