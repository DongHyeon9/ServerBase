#pragma once
#include "Container.h"

class ServerBase;

struct ServerEngineConfig
{
	SharedPtr<ServerBase> mainServer{};
	Vector<SharedPtr<ServerBase>> serverList{};
};

struct MemoryHeader
{
	uint64 allocSize{};

	MemoryHeader(uint64 Size) :allocSize(Size) {}

	static void* AttachHeader(MemoryHeader* Header, uint64 Size)
	{
		new(Header)MemoryHeader(Size);
		return reinterpret_cast<void*>(++Header);
	}

	static MemoryHeader* DetachHeader(void* Ptr)
	{
		return reinterpret_cast<MemoryHeader*>(Ptr) - 1;
	}
};