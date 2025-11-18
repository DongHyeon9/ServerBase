#pragma once
#include "Core/EngineCore.h"

class ServerEngine
{
public:
	bool Init(ServerEngineConfig Config);
	void Run();
	int32 Deinitialize();

private:
	ServerEngineConfig config{};
};

extern UniquePtr<ServerEngine> GEngine;