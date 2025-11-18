#include "ThreadManager.h"

bool ThreadManager::Init()
{
	ExpandPool_Internal(SERVER_INIT::THREAD_INIT_COUNT);
	bIsRunning = true;

	return true;
}

void ThreadManager::Deinitialize()
{
	{
		LockGuard lock(threadMtx);
		stop = true;
		bIsRunning = false;
	}

	condition.notify_all();

	for (Thread& worker : managingWorkers)
		if (worker.joinable())
			worker.join();

	for (Thread& worker : workers)
		if (worker.joinable())
			worker.join();
}

void ThreadManager::ExpandPool()
{
	ExpandPool_Internal(static_cast<uint64>(poolSize * 1.5f));
}

void ThreadManager::ExpandPool_Internal(uint64 NewSize)
{
	LockGuard lock{ threadMtx };
	for (uint64 i = poolSize; i < NewSize; ++i)
	{
		managingWorkers.emplace_back(BIND(&ThreadManager::ExecuteWorker, this));
	}
	poolSize = NewSize;
}

void ThreadManager::ExecuteWorker()
{
	InitThread();
	
	while (true)
	{
		Function<void()> task{};
		{
			UniqueLock lock{ threadMtx };

			condition.wait(lock, [this]() { return stop || !tasks.empty(); });
			if (stop && tasks.empty()) break;
			++usingCount;
			task = std::move(tasks.front());
			tasks.pop();
		}
		task();
		--usingCount;
	}

	DeinitThread();
}

void ThreadManager::InitThread()
{
	THREAD_ID = threadID++;
	LOG("Init : %d", THREAD_ID);
}

void ThreadManager::DeinitThread()
{
	LOG("Deinit : %d", THREAD_ID);
}
