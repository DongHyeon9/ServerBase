#pragma once
#include "Engine/ServerBase.h"

class TestServer1 : public ServerBase
{
public:
	bool Init()override;
	void Run()override;
	void Deinitialize()override;
};

