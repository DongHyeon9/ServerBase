#pragma once
#include "Header.h"

using BYTE = unsigned char;

using int8 = __int8;
using int16 = __int16;
using int32 = __int32;
using int64 = __int64;

using uint8 = unsigned __int8;
using uint16 = unsigned __int16;
using uint32 = unsigned __int32;
using uint64 = unsigned __int64;

template<typename T>
using Atomic = std::atomic<T>;

template<typename T>
using UniqueLock = std::unique_lock<T>;

template<typename T>
using LockGuard = std::lock_guard<T>;

template<typename T>
using SharedLock = std::shared_lock<T>;

template<typename T>
using Function = std::function<T>;

template<typename T>
using Future = std::future<T>;

template<typename T>
using UniquePtr = std::unique_ptr<T>;

template<typename T>
using SharedPtr = std::shared_ptr<T>;

template<typename T>
using WeakPtr = std::weak_ptr<T>;

using Mutex = std::mutex;
using SharedMutex = std::shared_mutex;
using ConditionVariable = std::condition_variable;
using Thread = std::thread;