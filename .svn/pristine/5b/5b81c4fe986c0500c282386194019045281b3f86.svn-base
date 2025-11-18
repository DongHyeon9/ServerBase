#pragma once
#include "SingletonManager.h"

class ThreadManager : public SingletonManager<ThreadManager>
{
private:
    std::vector<Thread> managingWorkers{};
    std::vector<Thread> workers{};

    std::queue<Function<void()>> tasks{};
    Mutex threadMtx{};

    ConditionVariable condition{};
    uint64 poolSize{};
    Atomic<uint64> usingCount{};

    bool bIsRunning{};
    bool stop{};

    Atomic<uint32> threadID{};

public:
    bool Init()override;
    void Deinitialize()override;
    bool IsRunning()const { return bIsRunning; }

    template<typename FUNC, typename... ARGS>
    auto Async(FUNC&& Func, ARGS&&... Args) -> std::future<std::invoke_result_t<FUNC, ARGS...>>
    {
        auto task{ std::make_shared<std::packaged_task<std::invoke_result_t<FUNC, ARGS...>()>>(BIND(std::forward<FUNC>(Func), std::forward<ARGS>(Args)...)) };
        Future<std::invoke_result_t<FUNC, ARGS...>> result{ task->get_future() };

        {
            LockGuard lock{ threadMtx };
            tasks.emplace([task]() { (*task)(); });
        }

        if (poolSize < SERVER_INIT::MAX_THREAD_COUNT && usingCount == poolSize)
            ExpandPool();

        condition.notify_one();

        return result;
    }

    template<typename FUNC, typename... ARGS>
    auto Launch(FUNC&& Func, ARGS&&... Args) -> std::future<std::invoke_result_t<FUNC, ARGS...>>
    {
        auto task{ std::make_shared<std::packaged_task<std::invoke_result_t<FUNC, ARGS...>()>>(BIND(std::forward<FUNC>(Func), std::forward<ARGS>(Args)...)) };
        Future<std::invoke_result_t<FUNC, ARGS...>> result{ task->get_future() };
        workers.emplace_back(Thread{ [this, task]() {
                InitThread();
                (*task)();
                DeinitThread();
            } });
        return result;
    }

private:
    void ExpandPool();
    void ExpandPool_Internal(uint64 NewSize);
    void ExecuteWorker();

private:
    void InitThread();
    void DeinitThread();
};