#include "MemoryManager.h"

MemoryPool::~MemoryPool()
{
	while (!queue.empty())
	{
		auto header = queue.front();
		queue.pop();
		free(header);
	}
}

void MemoryPool::Push(MemoryHeader* Ptr)
{
	LockGuard<SharedMutex> lock{ poolMtx };
	Ptr->allocSize = 0;
	queue.push(Ptr);
	--allocCount;
}

MemoryHeader* MemoryPool::Pop()
{
	MemoryHeader* header{};

	{
		LockGuard<SharedMutex> lock{ poolMtx };
		if (!queue.empty())
		{
			header = queue.front();
			queue.pop();
		}
	}

	if (header == nullptr)
	{
		header = reinterpret_cast<MemoryHeader*>(malloc(allocSize));
	}

	++allocCount;

	return header;
}

bool MemoryManager::Init()
{
	uint64 size{};
	uint64 tableIdx{};

	for (size = 32; size <= 1024; size += 32)
	{
		MemoryPool* pool = new MemoryPool(size);
		pools.emplace_back(pool);

		while (tableIdx <= size)
		{
			poolTable[tableIdx] = pool;
			tableIdx++;
		}
	}

	for (; size <= 2048; size += 128)
	{
		MemoryPool* pool = new MemoryPool(size);
		pools.emplace_back(pool);

		while (tableIdx <= size)
		{
			poolTable[tableIdx] = pool;
			tableIdx++;
		}
	}

	for (; size <= 4096; size += 256)
	{
		MemoryPool* pool = new MemoryPool(size);
		pools.emplace_back(pool);

		while (tableIdx <= size)
		{
			poolTable[tableIdx] = pool;
			tableIdx++;
		}
	}

	return true;
}

void MemoryManager::Deinitialize()
{
	for (auto pool : pools)
		delete pool;

	pools.clear();
}

void* MemoryManager::Allocate(uint64 Size)
{
	MemoryHeader* header{};

	const uint64 allocSize{ Size + sizeof(MemoryHeader) };

	if (allocSize > MEMORY::MAX_ALLOC_SIZE)
	{
		header = reinterpret_cast<MemoryHeader*>(malloc(allocSize));
	}
	else
	{
		header = poolTable[allocSize]->Pop();
	}

	return MemoryHeader::AttachHeader(header, Size);
}

void MemoryManager::Release(void* Ptr)
{
	MemoryHeader* header = MemoryHeader::DetachHeader(Ptr);
	const uint64 allocSize = header->allocSize;

	if (allocSize > MEMORY::MAX_ALLOC_SIZE)
	{
		free(header);
	}
	else
	{
		poolTable[allocSize]->Push(header);
	}
}