#pragma once
#include "Core/EngineCore.h"

class Memory
{
public:
	template<class TYPE,class... ARGS>
	static TYPE* New(ARGS&&... Args)
	{
		TYPE* memory = static_cast<TYPE*>(ALLOCATE(sizeof(TYPE)));

		new(memory)TYPE(std::forward<ARGS>(Args)...);
		return memory;
	}

	template<class TYPE>
	static void Delete(TYPE* Obj)
	{
		Obj->~TYPE();
		RELEASE(Obj);
	}
};

