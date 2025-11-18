#pragma once
#include "Core/PreProcess.h"
#include "Core/Struct.h"

namespace EngineUtils
{
	class SmartPointer
	{
	public:
		template<class TYPE, class... ARGS>
		static UniquePtr<TYPE> MakeUnique(ARGS&&... Args);

		template<class TYPE, class... ARGS>
		static SharedPtr<TYPE> MakeShared(ARGS&&... Args);
	};
}

#include "EngineUtil.inl"