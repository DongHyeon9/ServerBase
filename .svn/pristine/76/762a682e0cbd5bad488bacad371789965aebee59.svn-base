#pragma once
#include "Core/EngineCore.h"

template<class _TYPE>
class SingletonManager
{
protected:
	SingletonManager() {}

public:
	static _TYPE* GetInstance()
	{
		static _TYPE singleinst{};
		return &singleinst;
	}

	virtual bool Init() abstract;
	virtual void Deinitialize() abstract;
};
