#pragma once
#include "Enum.h"

#ifdef _DEBUG
extern std::mutex logMtx;
#endif

namespace SERVER_INIT
{
	constexpr uint8 THREAD_INIT_COUNT{ 4 };
	constexpr uint8 MAX_THREAD_COUNT{ 128 };
}

namespace MEMORY
{
	constexpr uint32 POOL_COUNT{ (1024 / 32) + (1024 / 128) + (2048 / 256) };
	constexpr uint32 MAX_ALLOC_SIZE{ 4096 };
}

namespace ALLOCATOR
{
	constexpr uint32 PAGE_SIZE{ 0x1000 };
}