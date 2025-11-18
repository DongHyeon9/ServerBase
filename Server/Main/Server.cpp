#include "Core/ServerCore.h"
#include "Engine/ServerEngine.h"
#include "Engine/Memory/Memory.h"

class Knight
{
public:
	Knight()
	{
		std::cout << "나이트 생성자" << std::endl;
	}

	~Knight()
	{
		std::cout << "나이트 소멸자" << std::endl;
	}

private:
	int32 hp{};
	int32 mp{};
};

int main()
{
	ServerEngineConfig config{};
	GEngine->Init(std::move(config));

	Knight* knight = Memory::New<Knight>();
	Memory::Delete(knight);

	GEngine->Run();
	
	return GEngine->Deinitialize();
}