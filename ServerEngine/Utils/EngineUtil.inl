#pragma once
#include "EngineUtil.h"

template<class TYPE, class ...ARGS>
inline UniquePtr<TYPE> EngineUtils::SmartPointer::MakeUnique(ARGS && ...Args)
{
	return std::make_unique<TYPE>(std::forward<ARGS>(Args)...);
}

template<class TYPE, class ...ARGS>
inline SharedPtr<TYPE> EngineUtils::SmartPointer::MakeShared(ARGS && ...Args)
{
	return std::make_shared<TYPE>(std::forward<ARGS>(Args)...);
}