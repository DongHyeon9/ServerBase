#include "ServerEngine.h"
#include "Manager/ThreadManager.h"
#include "Manager/MemoryManager.h"
#include "ServerBase.h"

UniquePtr<ServerEngine> GEngine = EngineUtils::SmartPointer::MakeUnique<ServerEngine>();

bool ServerEngine::Init(ServerEngineConfig Config)
{
	config = std::move(Config);

	ThreadManager::GetInstance()->Init();
	MemoryManager::GetInstance()->Init();

	return true;
}

void ServerEngine::Run()
{
	config.mainServer->Init();
	for (auto server : config.serverList)
	{
		server->Init();
		ThreadManager::GetInstance()->Async(std::bind(&ServerBase::Run, server));
	}
	config.mainServer->Run();
}

int32 ServerEngine::Deinitialize()
{
	for (auto server : config.serverList)
	{
		server->Deinitialize();
	}

	config.mainServer->Deinitialize();

	ThreadManager::GetInstance()->Deinitialize();
	MemoryManager::GetInstance()->Deinitialize();

	return 0;
}