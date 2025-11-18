#pragma once
#include "Value.h"
#include "PreProcess.h"

class BaseAllocator
{
public:
	static void* Allocate(uint64 Size);
	static void Release(void* Ptr);
};

#if defined(_WIN32)
class StompAllocator
{
public:
	static void* Allocate(uint64 Size);
	static void Release(void* Ptr);
};
#endif

template<class T>
class STLAllocator
{
public:
	using value_type = T;

	STLAllocator() {}
	template<class OTHER>
	STLAllocator(const STLAllocator<OTHER>&) {}

	T* allocate(size_t Count)
	{
		const int32 size{ static_cast<int32>(Count * sizeof(T)) };
		return static_cast<T*>(ALLOCATE(size));
	}

	void deallocate(T* Ptr, size_t Count)
	{
		RELEASE(Ptr);
	}
};

class PoolAllocator
{
public:
	static void* Allocate(uint64 Size);
	static void Release(void* Ptr);
};